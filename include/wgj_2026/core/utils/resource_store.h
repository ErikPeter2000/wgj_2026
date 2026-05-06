#pragma once

#include <cstdint>
#include <vector>

#include "proc_world/core/utils/handle.h"
#include "proc_world/core/utils/result.h"

namespace proc_world::utils {

/// @struct Slot
/// @brief A slot structure to hold a resource
/// @tparam T The type of resource stored in the slot.
template <typename T>
struct Slot {
  T resource;          ///< The actual resource stored in the slot.
  uint32_t generation; ///< The generation of the resource for validity checks.
};

/// @class ResourceStore
/// @brief A generic resource store for managing resources.
///
/// Not thread safe.
/// @tparam T The type of resource to store.
template <typename T>
class ResourceStore {
public:
  /// @brief Adds a new resource to the store by copying it.
  /// @param resource The resource to add.
  /// @return A handle to the added resource.
  Handle<T> add(const T &resource) {
    return addNextFree(resource);
  }

  /// @brief Adds a new resource to the store using move semantics.
  /// @param resource The resource to add.
  /// @return A handle to the added resource.
  Handle<T> add(T &&resource) {
    return addNextFree(std::move(resource));
  }

  /// @brief Retrieves a resource from the store using its handle.
  /// @param handle The handle of the resource to retrieve.
  /// @return A Result containing a pointer to the resource or an error message otherwise.
  Result<T *> get(const Handle<T> &handle) {
    // Validate the handle
    if (!handle.isValid()) {
      return Result<T *>("Invalid handle: handle is marked as invalid.");
    }

    // Check index bounds
    if (handle.index >= slots.size()) {
      return Result<T *>(std::format("Invalid handle: index {} out of bounds {}.",
                                     handle.index,
                                     slots.size()));
    }

    // Assert generation
    Slot<T> &slot = slots[handle.index];
    if (slot.generation != handle.generation) {
      return Result<T *>(std::format("Invalid handle: index {}, got generation {}, expected {}.",
                                     handle.index,
                                     handle.generation,
                                     slot.generation));
    }

    // Return the resource
    return Result<T *>(&slot.resource);
  }

  /// @brief Returns a constant iterator to the beginning of the resource slots.
  /// @return Const iterator to the beginning.
  inline typename std::vector<Slot<T>>::const_iterator begin() const {
    return slots.cbegin();
  }

  /// @brief Returns a constant iterator to the end of the resource slots.
  /// @return Const iterator to the end.
  inline typename std::vector<Slot<T>>::const_iterator end() const {
    return slots.cend();
  }

private:
  std::vector<Slot<T>> slots;      ///< The vector of slots storing resources.
  std::vector<size_t> freeIndices; ///< The vector of free indices for resource reuse.

  /// @brief Adds a resource to the next free slot or creates a new slot if none are free.
  Handle<T> addNextFree(T &&resource) {
    size_t index;
    uint32_t generation;

    if (!freeIndices.empty()) {
      // Reuse a free slot
      index = freeIndices.back();
      freeIndices.pop_back();
      Slot<T> &slot = slots[index];
      slot.resource = std::forward<T>(resource);
      slot.generation++;
      generation = slot.generation;
    } else {
      // Create a new slot
      index = slots.size();
      slots.push_back(Slot<T>{std::forward<T>(resource), 0});
      generation = 0;
    }

    return Handle<T>{index, generation};
  }
};

} // namespace proc_world::utils
