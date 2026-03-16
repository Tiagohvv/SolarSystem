#include "Utils.hpp"

std::optional<std::filesystem::path> Utils::findFileInAssets(const std::string& filename) {
  std::filesystem::path inputPath(filename);

  if (std::filesystem::exists(inputPath)) {
    return std::filesystem::absolute(inputPath);
  }

  std::filesystem::path cwd = std::filesystem::current_path();

  std::filesystem::path fromCwd = cwd / inputPath;
  if (std::filesystem::exists(fromCwd)) {
    return fromCwd;
  }

  std::filesystem::path assetsPath = cwd / "assets";

  std::filesystem::path fromAssets = assetsPath / inputPath;
  if (std::filesystem::exists(fromAssets)) {
    return fromAssets;
  }

  std::string filenameOnly = inputPath.filename().string();
  if (std::filesystem::exists(assetsPath)) {
    for (const auto& entry : std::filesystem::recursive_directory_iterator(assetsPath)) {
      if (entry.is_regular_file() && entry.path().filename() == filenameOnly) {
        return entry.path();
      }
    }
  }

  return {};
}
