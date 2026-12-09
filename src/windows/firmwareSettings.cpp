#include "firmwareSettings.h"

#include <string>
#include <vector>
#include <windows.h>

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
