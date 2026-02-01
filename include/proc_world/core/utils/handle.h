#pragma once

#include <cstddef>
#include <cstdint>

namespace proc_world::utils {

/// @struct Handle
/// @brief A generic handle structure for resource management.
/// @tparam T The type of resource the handle refers to.
template <typename T>
struct Handle {
  size_t index;        ///< The index of the resource in the store.
  uint32_t generation; ///< The generation of the resource for validity checks.
};

} // namespace proc_world::utils
