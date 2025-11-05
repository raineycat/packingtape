#include <print>
#include <filesystem>
#include <toml++/toml.hpp>

int main(int argc, char **argv) {
  std::println("meow");

  std::filesystem::path inputFile = "packt.toml";
  if (argc > 1) {
    inputFile = argv[1];
  }

  if(!std::filesystem::exists(inputFile)) {
    std::println("Failed to find a manifest file!");
    return 1;
  }

  std::println("Loading manifest '{}'...", inputFile.filename().string());

  return 0;
}
