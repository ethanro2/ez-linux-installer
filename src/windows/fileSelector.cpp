#include "fileSelector.h"
#include <cstdint>
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
#include <windows.h>
#include <winioctl.h>

namespace {
struct usbDrive {
    DWORD number;
    std::uint64_t size;
};

bool getUsbDriveInfo(DWORD number, std::uint64_t& size)
{
    const std::string devicePath = "\\\\.\\PhysicalDrive" + std::to_string(number);
    HANDLE device = CreateFileA(devicePath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, OPEN_EXISTING, 0, nullptr);
    if (device == INVALID_HANDLE_VALUE) {
        return false;
    }

    STORAGE_PROPERTY_QUERY query = {};
    query.PropertyId = StorageDeviceProperty;
    query.QueryType = PropertyStandardQuery;
    alignas(STORAGE_DEVICE_DESCRIPTOR) BYTE descriptorBuffer[1024] = {};
    DWORD bytesReturned = 0;
    const BOOL descriptorRead = DeviceIoControl(device, IOCTL_STORAGE_QUERY_PROPERTY,
        &query, sizeof(query), descriptorBuffer, sizeof(descriptorBuffer), &bytesReturned, nullptr);
    const bool isUsb = descriptorRead &&
        reinterpret_cast<const STORAGE_DEVICE_DESCRIPTOR*>(descriptorBuffer)->BusType == BusTypeUsb;

    GET_LENGTH_INFORMATION length = {};
    const BOOL sizeRead = isUsb && DeviceIoControl(device, IOCTL_DISK_GET_LENGTH_INFO,
        nullptr, 0, &length, sizeof(length), &bytesReturned, nullptr);
    CloseHandle(device);

    if (!sizeRead || length.Length.QuadPart <= 0) {
        return false;
    }

    size = static_cast<std::uint64_t>(length.Length.QuadPart);
    return true;
}
}

std::string openFilePicker() {
    OPENFILENAMEA ofn;
    char fileBuffer[260] = {0};

    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = fileBuffer;
    ofn.nMaxFile = sizeof(fileBuffer);
    ofn.lpstrFilter = "All Files\0*.*\0Text Files\0*.txt\0\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = nullptr;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = nullptr;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameA(&ofn) == TRUE) {
        std::string selectedPath = fileBuffer;
        return selectedPath;
    }

    return "";
}

std::string driveSelector() {
    std::vector<usbDrive> drives;
    for (DWORD number = 0; number < 64; ++number) {
        std::uint64_t size = 0;
        if (getUsbDriveInfo(number, size)) {
            drives.push_back({number, size});
        }
    }

    if (drives.empty()) {
        std::cout << "No accessible USB disks were found. Run this program as administrator and reconnect the USB drive." << std::endl;
        return "";
    }

    std::cout << "USB disks (all data on the selected disk will be erased):" << std::endl;
    for (std::size_t index = 0; index < drives.size(); ++index) {
        std::cout << index + 1 << ") PhysicalDrive" << drives[index].number << " - "
            << std::fixed << std::setprecision(2)
            << static_cast<double>(drives[index].size) / 1000000000.0 << " GB" << std::endl;
    }

    std::cout << "Select a disk by number, or enter 0 to cancel: ";
    std::size_t selection = 0;
    if (!(std::cin >> selection) || selection == 0 || selection > drives.size()) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        return "";
    }

    return "\\\\.\\PhysicalDrive" + std::to_string(drives[selection - 1].number);
}