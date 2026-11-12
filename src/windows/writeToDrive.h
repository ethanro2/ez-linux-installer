#include <cstdint>
#include <string>


std::uint64_t returnDriveSize(std::string drivePath);

std::uint64_t returnISOSize(std::string filePath);

bool sufficientSpace(std::uint64_t driveSize, std::uint64_t isoSize);

bool writeToDrive(std::string filePath, std::string drivePath, bool sizeRequirement);

