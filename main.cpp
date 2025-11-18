#include "manifest.hpp"
#include "rule.hpp"
#include "zip.hpp"
#include <filesystem>
#include <print>
#include <fstream>
#include <toml++/toml.hpp>

int main(int argc, char **argv) {
  std::println("meow");

  std::filesystem::path inputFile = "packt.toml";
  std::filesystem::path basePath = std::filesystem::current_path();

  if (argc > 1) {
    inputFile = argv[1];
    basePath = inputFile.parent_path();
  }

  if (!std::filesystem::exists(inputFile)) {
    std::println("Failed to find a manifest file!");
    return 1;
  }

  std::println("Loading manifest '{}'...", inputFile.filename().string());
  PackageManifest manifest;

  toml::table parse;
  try {
    parse = toml::parse_file(inputFile.string());
  } catch (const toml::parse_error &e) {
    std::println("Failed to parse manifest! {}", e.what());
    return 1;
  }

  const auto packageName = parse["package"]["name"].value<std::string>();
  if (!packageName.has_value()) {
    std::println("No package name was specified!");
    return 1;
  }
  manifest.packageName = packageName.value();

  const auto outputFile = parse["package"]["output"].value<std::string>();
  if (outputFile.has_value()) {
    manifest.outputFile = basePath / outputFile.value();
  } else {
    manifest.outputFile = basePath / inputFile.filename().replace_extension(".zip");
  }

  const auto sourceDir = parse["package"]["source"].value<std::string>();
  if (sourceDir.has_value()) {
    manifest.sourceDirectory = basePath / sourceDir.value();
  } else {
    manifest.sourceDirectory = basePath;
  }

  const auto compressionThreshold = parse["package"]["compression"].value<std::size_t>();
  if (compressionThreshold.has_value()) {
    manifest.compressionThreshold = compressionThreshold.value();
  } else {
    manifest.compressionThreshold = 10'000;
  }

  std::vector<ExcludeRule> excludeRules;
  for (auto &val : *parse["package"]["exclude"].as_array()) {
    const auto exclude = *val.as_table();

    const auto filename = exclude["filename"].value<std::string>();
    if (filename.has_value()) {
      excludeRules.emplace_back(RuleType::FILENAME, filename.value());
      continue;
    }

    const auto extension = exclude["extension"].value<std::string>();
    if (extension.has_value()) {
      excludeRules.emplace_back(RuleType::EXTENSION, extension.value());
      continue;
    }

    const auto regex = exclude["regex"].value<std::string>();
    if (regex.has_value()) {
      excludeRules.emplace_back(RuleType::REGEX, regex.value());
      continue;
    }

    const auto dirname = exclude["dirname"].value<std::string>();
    if (dirname.has_value()) {
      excludeRules.emplace_back(RuleType::DIRNAME, dirname.value());
      continue;
    }

    std::println("WARNING: No type specified for an exclude rule!");
  }

  std::println("Loaded package: {}", manifest.packageName);
  std::vector<std::filesystem::path> included;
  
  for (const auto &entry : std::filesystem::recursive_directory_iterator(
           manifest.sourceDirectory)) {
    if (entry.is_directory())
      continue;

    bool exclude = false;
    for (auto &rule : excludeRules) {
      if (rule.matches(entry.path())) {
        exclude = true;
        break;
      }
    }

    if (exclude) {
      // std::println("- {}", entry.path().string());
      continue;
    }

    included.push_back(entry.path());
  }

  std::println("Packing...");
  {
    PackageZipper zip(manifest.outputFile.string());

    std::string metadata = "-= PackingTape Archive: " + manifest.packageName + " =-";

    for(const auto& path : included) {
      const auto p = std::filesystem::relative(path, manifest.sourceDirectory);
      metadata += "\n- " + p.string();

      std::ifstream ifs(p, std::ios::binary | std::ios::ate);
      if(ifs.fail()) {
        std::println("! {} FAILBIT", p.string());
        continue;
      }
      
      const auto fsz = ifs.tellg();
      ifs.seekg(0, std::ios::beg);

      bool shouldCompress = fsz >= manifest.compressionThreshold;
      std::println("+ {}: {}{}", p.string(), static_cast<std::size_t>(fsz), shouldCompress ? "*" : "");

      std::vector<char> buf(fsz);
      ifs.read(buf.data(), fsz);
      zip.writeEntry(p.string(), buf.data(), fsz, shouldCompress);
    }
    
    zip.writeEntry(".packt.txt", metadata.c_str(), metadata.length() + 1, false);
  }

  std::println("Finished!");

  return 0;
}
