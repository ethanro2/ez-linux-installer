#include "writeToDrive.h"
#include <iostream>
#include <windows.h>

namespace {
std::string fileNameFromPath(const std::string& path)
{
	const std::size_t separator = path.find_last_of("/\\");
	return separator == std::string::npos ? path : path.substr(separator + 1);
}
}

std::uint64_t returnDriveSize(std::string drivePath)
{
	ULARGE_INTEGER availableBytes = {};
	if (!GetDiskFreeSpaceExA(drivePath.c_str(), &availableBytes, nullptr, nullptr)) {
		return 0;
	}

	return availableBytes.QuadPart;
}

std::uint64_t returnISOSize(std::string filePath)
{
	HANDLE file = CreateFileA(
		filePath.c_str(),
		0,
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

bool sufficientSpace(uint64_t driveSize, uint64_t isoSize)
{
    if (driveSize >= isoSize) {
        return true;
    } else {
        return false;   
    }
}

void writeToDrive(std::string filePath, std::string drivePath, bool sizeRequirement)
{
	if (filePath.empty() || drivePath.empty()) {
		std::cout << "A source ISO and destination drive must be selected." << std::endl;
		return;
	}

	if (!sizeRequirement) {
		std::cout << "Insufficient drive space. Please select a different drive or clear space on the selected drive." << std::endl;
		return;
	}

	const std::string fileName = fileNameFromPath(filePath);
	if (fileName.empty()) {
		std::cout << "The selected ISO path does not contain a file name." << std::endl;
		return;
	}

	if (drivePath.back() != '\\' && drivePath.back() != '/') {
		drivePath += '\\';
	}
	const std::string destinationPath = drivePath + fileName;

	if (!CopyFileA(filePath.c_str(), destinationPath.c_str(), TRUE)) {
		std::cout << "Failed to copy the ISO to the selected drive (Windows error "
			<< GetLastError() << ")." << std::endl;
		return;
	}

	std::cout << "ISO copied to " << destinationPath << std::endl;
}

