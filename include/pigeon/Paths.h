#pragma once

#include <filesystem>

namespace pigeon {

// Finds the assets directory that holds templates/, shared/, and images/.
//
// Search order:
//   1. The PIGEON_ASSETS environment variable, if it points at an assets root.
//   2. Walk up from the executable, then from the current directory, looking
//      for a folder that contains templates/ and shared/.
//
// Throws std::runtime_error when nothing matches, with a hint to set
// PIGEON_ASSETS. The GUI and the CLI both start here.
std::filesystem::path FindAssetsRoot();

}  // namespace pigeon
