#pragma once

#include <cstddef>
#include <cstdint>

namespace proc_world::utils {

/// @struct Handle
/// @brief A generic handle structure for resource management.
/// @tparam T The type of resource the handle refers to.
template <typename T>
class Handle {
public:
  size_t index;        ///< The index of the resource in the store.
  uint32_t generation; ///< The generation of the resource for validity checks.

  /// @brief Default constructor initializing index and generation to zero.
  Handle() : index(0), generation(0), valid(false) {}

  /// @brief Parameterized constructor to create a handle with specified index and generation.
  /// @param index The index of the resource.
  /// @param generation The generation of the resource.
  Handle(size_t index, uint32_t generation) : index(index), generation(generation), valid(true) {}

  /// @brief Invalidates the handle.
  inline void invalidate() { valid = false; }

  /// @brief Checks if the handle is valid.
  /// @return True if the handle is valid, false otherwise.
  inline bool isValid() const noexcept { return valid; }

private:
  bool valid = false; ///< Internal flag to indicate if the handle is valid.
};

} // namespace proc_world::utils
