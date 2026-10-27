#include "writeToDrive.h"
#include <windows.h>

std::uint64_t returnDriveSize(std::string drivePath)
{
	ULARGE_INTEGER totalBytes = {};
	if (!GetDiskFreeSpaceExA(drivePath.c_str(), nullptr, &totalBytes, nullptr)) {
		return 0;
	}

	return totalBytes.QuadPart;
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
    if(!sizeRequirement)
    {
        std::cout << "Insuffient drive space. Please select a different drive or clear space on selected drive." << std::endl;
        return;
    }

    
}

