#pragma once

#include <string>
#include <vector>
#include <filesystem>

struct PackageManifest {
  std::string packageName;
  std::filesystem::path outputFile;
  std::filesystem::path sourceDirectory;

  std::vector<std::string> includePatterns;
  std::vector<std::string> excludePatterns;
};
