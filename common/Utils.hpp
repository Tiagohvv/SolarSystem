#pragma once

#include <filesystem>
#include <optional>
namespace Utils {
  std::optional<std::filesystem::path> findFileInAssets(const std::string& filename);
}
