#include "rule.hpp"
#include <print>
#include <regex>

ExcludeRule::ExcludeRule(RuleType t, const std::string &c)
    : type(t), content(c) {}

bool ExcludeRule::matches(const std::filesystem::path &p) {
  switch (type) {
  case RuleType::FILENAME:
    return p.filename().string() == content;

  case RuleType::EXTENSION:
    return p.extension().string() == content;

  case RuleType::REGEX: {
    try {
      std::regex re(content);
      return std::regex_match(p.string(), re);
    } catch (...) {
      std::println("WARNING: Invalid regex rule: '{}'!", content);
      return false;
    }
  }

  case RuleType::DIRNAME: {
    if (!p.has_parent_path())
      return false;

    auto parent = p;
    do {
      // std::println("P: {} ({})", parent.filename().string(), parent.filename().string() == content);

      if (parent.filename().string() == content)
        return true;

      if (parent == parent.root_path())
        break;

      parent = parent.parent_path();
    } while (parent.has_parent_path());
    return false;
  }

  default:
    return false;
  }
}
