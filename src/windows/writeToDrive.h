#include "fileSelector.h"
#include "all.h"
#include <cstdint>


std::uint64_t returnDriveSize(std::string drivePath);

std::uint64_t returnISOSize(std::string filePath);

bool sufficientSpace(int returnDriveSize, int isoSize);

void writeToDrive(std::string filePath, std::string drivePath, bool sizeRequirement);

