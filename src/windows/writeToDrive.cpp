#include "writeToDrive.h"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include <winioctl.h>

namespace {
class scopedHandle {
public:
	explicit scopedHandle(HANDLE handle) : handle_(handle) {}
	~scopedHandle()
	{
		if (handle_ != INVALID_HANDLE_VALUE && handle_ != nullptr) {
			CloseHandle(handle_);
		}
	}

	HANDLE get() const { return handle_; }
	bool isValid() const { return handle_ != INVALID_HANDLE_VALUE && handle_ != nullptr; }

private:
	HANDLE handle_;
};

struct lockedVolumes {
	std::vector<HANDLE> handles;
	~lockedVolumes()
	{
		for (HANDLE handle : handles) {
			CloseHandle(handle);
		}
	}
};

bool getUsbDiskDetails(HANDLE disk, DWORD& diskNumber, std::uint64_t& diskSize)
{
	STORAGE_DEVICE_NUMBER deviceNumber = {};
	DWORD bytesReturned = 0;
	if (!DeviceIoControl(disk, IOCTL_STORAGE_GET_DEVICE_NUMBER, nullptr, 0,
		&deviceNumber, sizeof(deviceNumber), &bytesReturned, nullptr)) {
		return false;
	}

	STORAGE_PROPERTY_QUERY query = {};
	query.PropertyId = StorageDeviceProperty;
	query.QueryType = PropertyStandardQuery;
	alignas(STORAGE_DEVICE_DESCRIPTOR) BYTE descriptorBuffer[1024] = {};
	if (!DeviceIoControl(disk, IOCTL_STORAGE_QUERY_PROPERTY, &query, sizeof(query),
		descriptorBuffer, sizeof(descriptorBuffer), &bytesReturned, nullptr) ||
		bytesReturned < sizeof(STORAGE_DEVICE_DESCRIPTOR)) {
		return false;
	}
	const auto* descriptor = reinterpret_cast<const STORAGE_DEVICE_DESCRIPTOR*>(descriptorBuffer);
	if (descriptor->BusType != BusTypeUsb) {
		return false;
	}

	GET_LENGTH_INFORMATION length = {};
	if (!DeviceIoControl(disk, IOCTL_DISK_GET_LENGTH_INFO, nullptr, 0,
		&length, sizeof(length), &bytesReturned, nullptr) || length.Length.QuadPart <= 0) {
		return false;
	}

	diskNumber = deviceNumber.DeviceNumber;
	diskSize = static_cast<std::uint64_t>(length.Length.QuadPart);
	return true;
}

bool getVolumeDiskNumbers(const std::string& volumeName, std::vector<DWORD>& diskNumbers)
{
	std::string devicePath = volumeName;
	if (!devicePath.empty() && devicePath.back() == '\\') {
		devicePath.pop_back();
	}
	scopedHandle volume(CreateFileA(devicePath.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE,
		nullptr, OPEN_EXISTING, 0, nullptr));
	if (!volume.isValid()) {
		return false;
	}

	std::vector<std::uint64_t> extentsBuffer(1024);
	DWORD bytesReturned = 0;
	if (!DeviceIoControl(volume.get(), IOCTL_VOLUME_GET_VOLUME_DISK_EXTENTS,
		nullptr, 0, extentsBuffer.data(),
		static_cast<DWORD>(extentsBuffer.size() * sizeof(extentsBuffer[0])),
		&bytesReturned, nullptr)) {
		return false;
	}

	const auto* extents = reinterpret_cast<const VOLUME_DISK_EXTENTS*>(extentsBuffer.data());
	for (DWORD index = 0; index < extents->NumberOfDiskExtents; ++index) {
		diskNumbers.push_back(extents->Extents[index].DiskNumber);
	}
	return !diskNumbers.empty();
}

bool getWindowsDiskNumbers(std::vector<DWORD>& diskNumbers)
{
	char windowsDirectory[MAX_PATH] = {};
	if (GetWindowsDirectoryA(windowsDirectory, MAX_PATH) == 0) {
		return false;
	}

	char volumePath[MAX_PATH] = {};
	char volumeName[MAX_PATH] = {};
	if (!GetVolumePathNameA(windowsDirectory, volumePath, MAX_PATH) ||
		!GetVolumeNameForVolumeMountPointA(volumePath, volumeName, MAX_PATH)) {
		return false;
	}

	return getVolumeDiskNumbers(volumeName, diskNumbers);
}

bool lockVolumesOnDisk(DWORD diskNumber, lockedVolumes& volumes)
{
	char volumeName[MAX_PATH] = {};
	HANDLE search = FindFirstVolumeA(volumeName, MAX_PATH);
	if (search == INVALID_HANDLE_VALUE) {
		return false;
	}

	bool success = true;
	do {
		std::vector<DWORD> diskNumbers;
		if (!getVolumeDiskNumbers(volumeName, diskNumbers)) {
			success = false;
			break;
		}
		if (std::find(diskNumbers.begin(), diskNumbers.end(), diskNumber) == diskNumbers.end()) {
			continue;
		}

		std::string devicePath = volumeName;
		if (!devicePath.empty() && devicePath.back() == '\\') {
			devicePath.pop_back();
		}
		HANDLE volume = CreateFileA(devicePath.c_str(), GENERIC_READ | GENERIC_WRITE,
			FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
		if (volume == INVALID_HANDLE_VALUE) {
			success = false;
			break;
		}

		DWORD bytesReturned = 0;
		if (!DeviceIoControl(volume, FSCTL_LOCK_VOLUME, nullptr, 0, nullptr, 0,
			&bytesReturned, nullptr)) {
			CloseHandle(volume);
			success = false;
			break;
		}
		volumes.handles.push_back(volume);
	} while (FindNextVolumeA(search, volumeName, MAX_PATH));

	const DWORD enumerationError = GetLastError();
	FindVolumeClose(search);
	if (!success || enumerationError != ERROR_NO_MORE_FILES) {
		return false;
	}

	for (HANDLE volume : volumes.handles) {
		DWORD bytesReturned = 0;
		if (!DeviceIoControl(volume, FSCTL_DISMOUNT_VOLUME, nullptr, 0,
			nullptr, 0, &bytesReturned, nullptr)) {
			return false;
		}
	}
	return true;
}
}

std::uint64_t returnDriveSize(std::string drivePath)
{
	scopedHandle disk(CreateFileA(drivePath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
		nullptr, OPEN_EXISTING, 0, nullptr));
	if (!disk.isValid()) {
		return 0;
	}

	DWORD diskNumber = 0;
	std::uint64_t diskSize = 0;
	return getUsbDiskDetails(disk.get(), diskNumber, diskSize) ? diskSize : 0;
}

std::uint64_t returnISOSize(std::string filePath)
{
	HANDLE file = CreateFileA(
		filePath.c_str(),
		GENERIC_READ,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		nullptr,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		nullptr);
	if (file == INVALID_HANDLE_VALUE) {
		return 0;
	}

	LARGE_INTEGER fileSize = {};
	const BOOL sizeRetrieved = GetFileSizeEx(file, &fileSize);
	CloseHandle(file);

	if (!sizeRetrieved || fileSize.QuadPart < 0) {
		return 0;
	}

	return static_cast<std::uint64_t>(fileSize.QuadPart);
}

bool sufficientSpace(std::uint64_t driveSize, std::uint64_t isoSize)
{
	return driveSize >= isoSize;
}

bool writeToDrive(std::string filePath, std::string drivePath, bool sizeRequirement)
{
	if (!sizeRequirement) {
		std::cout << "The selected USB disk is smaller than the ISO or its capacity could not be read." << std::endl;
        return false;
    }

	if (filePath.empty() || drivePath.empty()) {
		std::cout << "A source ISO and USB disk must be selected." << std::endl;
		return false;
	}

	scopedHandle source(CreateFileA(filePath.c_str(), GENERIC_READ, FILE_SHARE_READ,
		nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr));
	if (!source.isValid()) {
		std::cout << "Could not open the ISO file (Windows error " << GetLastError() << ")." << std::endl;
		return false;
	}

	scopedHandle disk(CreateFileA(drivePath.c_str(), GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_FLAG_WRITE_THROUGH, nullptr));
	if (!disk.isValid()) {
		std::cout << "Could not open the USB disk for writing. Run this program as administrator "
			"and close programs using the disk (Windows error " << GetLastError() << ")." << std::endl;
		return false;
	}

	DWORD diskNumber = 0;
	std::uint64_t diskSize = 0;
	if (!getUsbDiskDetails(disk.get(), diskNumber, diskSize)) {
		std::cout << "The target is not an accessible USB physical disk; no data was written." << std::endl;
		return false;
	}

	std::vector<DWORD> windowsDiskNumbers;
	if (!getWindowsDiskNumbers(windowsDiskNumbers)) {
		std::cout << "Could not identify the Windows system disk, so the write was cancelled." << std::endl;
		return false;
	}
	if (std::find(windowsDiskNumbers.begin(), windowsDiskNumbers.end(), diskNumber) != windowsDiskNumbers.end()) {
		std::cout << "Refusing to overwrite the disk containing Windows." << std::endl;
		return false;
	}

	LARGE_INTEGER imageSize = {};
	if (!GetFileSizeEx(source.get(), &imageSize) || imageSize.QuadPart <= 0) {
		std::cout << "The selected ISO is empty or its size could not be read." << std::endl;
		return false;
	}
	if (static_cast<std::uint64_t>(imageSize.QuadPart) > diskSize) {
		std::cout << "The USB disk is smaller than the ISO." << std::endl;
		return false;
	}

	std::cout << "This will erase all data on PhysicalDrive" << diskNumber << " ("
		<< diskSize << " bytes). Type ERASE to continue: ";
	std::string confirmation;
	std::getline(std::cin >> std::ws, confirmation);
	if (confirmation != "ERASE") {
		std::cout << "Write cancelled." << std::endl;
		return false;
	}

	lockedVolumes volumes;
	if (!lockVolumesOnDisk(diskNumber, volumes)) {
		std::cout << "Could not lock and dismount every mounted volume on the USB disk. "
			"Close programs using it and retry; no image was written." << std::endl;
		return false;
	}

	std::vector<char> buffer(1024 * 1024);
	std::uint64_t remaining = static_cast<std::uint64_t>(imageSize.QuadPart);
	std::uint64_t totalWritten = 0;
	std::uint64_t lastReportedPercent = 0;
	bool writeSucceeded = true;
	while (remaining > 0) {
		const DWORD requested = static_cast<DWORD>(std::min<std::uint64_t>(buffer.size(), remaining));
		DWORD bytesRead = 0;
		if (!ReadFile(source.get(), buffer.data(), requested, &bytesRead, nullptr) || bytesRead == 0) {
			writeSucceeded = false;
			break;
		}

		DWORD offset = 0;
		while (offset < bytesRead) {
			DWORD bytesWritten = 0;
			if (!WriteFile(disk.get(), buffer.data() + offset, bytesRead - offset, &bytesWritten, nullptr) || bytesWritten == 0) {
				writeSucceeded = false;
				break;
			}
			offset += bytesWritten;
		}
		if (!writeSucceeded) {
			break;
		}

		remaining -= bytesRead;
		totalWritten += bytesRead;
		const std::uint64_t percent = totalWritten * 100 / static_cast<std::uint64_t>(imageSize.QuadPart);
		if (percent != lastReportedPercent) {
			std::cout << "\rWriting ISO: " << percent << "%" << std::flush;
			lastReportedPercent = percent;
		}
	}

	if (!writeSucceeded || !FlushFileBuffers(disk.get())) {
		std::cout << "\nThe USB write did not complete successfully (Windows error "
			<< GetLastError() << "). The disk may now contain an incomplete image." << std::endl;
		return false;
	}

	std::cout << "\nISO image written successfully. You can now safely remove the USB disk." << std::endl;
	return true;
}

