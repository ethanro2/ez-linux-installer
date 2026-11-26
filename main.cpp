#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include "src/windows/fileSelector.h"
#include "src/windows/writeToDrive.h"

namespace {
bool restartToFirmwareSettings()
{
	wchar_t systemDirectory[MAX_PATH] = {};
	const UINT directoryLength = GetSystemDirectoryW(systemDirectory, MAX_PATH);
	if (directoryLength == 0 || directoryLength >= MAX_PATH) {
		return false;
	}

	std::wstring commandLine = L"\"" + std::wstring(systemDirectory) + L"\\shutdown.exe\" /r /fw /t 0";
	std::vector<wchar_t> mutableCommandLine(commandLine.begin(), commandLine.end());
	mutableCommandLine.push_back(L'\0');

	STARTUPINFOW startupInfo = {};
	startupInfo.cb = sizeof(startupInfo);
	PROCESS_INFORMATION processInfo = {};
	if (!CreateProcessW(nullptr, mutableCommandLine.data(), nullptr, nullptr, FALSE,
		CREATE_NO_WINDOW, nullptr, nullptr, &startupInfo, &processInfo)) {
		return false;
	}

	WaitForSingleObject(processInfo.hProcess, 5000);
	DWORD exitCode = 1;
	const bool succeeded = GetExitCodeProcess(processInfo.hProcess, &exitCode) && exitCode == 0;
	CloseHandle(processInfo.hThread);
	CloseHandle(processInfo.hProcess);
	return succeeded;
}
}

int main()
{
	const std::string isoPath = openFilePicker();
	if (isoPath.empty()) {
		std::cout << "No ISO selected; exiting." << std::endl;
		return 1;
	}

	const std::string drivePath = driveSelector();
	if (drivePath.empty()) {
		std::cout << "No USB disk selected; exiting." << std::endl;
		return 1;
	}

	const bool sizeRequirement = sufficientSpace(returnDriveSize(drivePath), returnISOSize(isoPath));
	if (!writeToDrive(isoPath, drivePath, sizeRequirement)) {
		return 1;
	}

	std::cout << "The USB is ready to boot.\n"
		"After restart, find Boot, Boot Options, or Boot Override and choose the USB by its name "
		"(often shown as UEFI: <USB name>). Menu names vary by computer.\n"
		"This opens firmware settings but does not select the USB automatically. Save your work.\n"
		"Restart into UEFI firmware settings now? (y/n): ";
	char response = 'n';
	std::cin >> response;
	if (response == 'y' || response == 'Y') {
		if (!restartToFirmwareSettings()) {
			std::cout << "Could not request a restart to UEFI settings. Restart manually and use your PC's "
				"one-time boot menu key to choose the USB." << std::endl;
			return 1;
		}
	}
	return 0;
}