#pragma once

#include <string>
#include <vector>
#include <filesystem>

struct PackageManifest {
  std::string packageName;
  std::filesystem::path outputFile;
  std::filesystem::path sourceDirectory;
  size_t compressionThreshold;
};
