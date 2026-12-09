#include "application.h"

#include <iostream>
#include <string>

#include "windows/fileSelector.h"
#include "windows/firmwareSettings.h"
#include "windows/writeToDrive.h"

int runInstallerApplication()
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
