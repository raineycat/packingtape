#pragma once

#include <filesystem>
#include <string>

enum class RuleType { FILENAME, EXTENSION, REGEX, DIRNAME };

struct ExcludeRule {
  RuleType type;
  std::string content;

  ExcludeRule(RuleType t, const std::string &c);
  bool matches(const std::filesystem::path &p);
};
