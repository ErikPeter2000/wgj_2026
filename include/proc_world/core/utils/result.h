#pragma once

#include <expected>
#include <sstream>
#include <string>
#include <vector>

/// Checks the result of an operation without moving it. If the result contains an error,
/// propagates the error by returning it from the current function.
#define PROPAGATE_ERROR_REF(op) \
  {                             \
    auto res = &(op);           \
    if (res->hasError()) {      \
      return res->error();      \
    }                           \
  }

/// Checks the result of an operation. If the result contains an error,
/// propagates the error by returning it from the current function.
#define PROPAGATE_ERROR(op) \
  {                         \
    auto res = (op);        \
    if (res.hasError()) {   \
      return res.error();   \
    }                       \
  }

namespace proc_world::utils {

/// @class Result<T>
/// @brief A template class to encapsulate operation results, supporting both
/// success and error states.
/// @tparam T Type of the successful result.
template <typename T>
class [[nodiscard]] Result {
public:
  /// @brief Constructors for success and error states.
  Result() : result_(T{}) {}

  /// @brief Constructs a successful result.
  /// @param value The successful value.
  Result(const T &value) : result_(value) {}

  /// @brief Constructs a successful result with move semantics.
  /// @param value The successful value.
  Result(T &&value) : result_(std::move(value)) {}

  /// @brief Constructs an error result.
  /// @param error The error message.
  Result(const std::string &error) : result_(std::unexpected(error)) {}

  /// @brief Constructs an error result with move semantics.
  /// @param error The error message.
  Result(std::string &&error) : result_(std::unexpected(std::move(error))) {}

  /// @brief Conversion constructor from Result<U> to Result<T>.
  /// Allows implicit conversion when error propagation is needed.
  template <typename U>
  Result(const Result<U> &other) {
    if (other.hasError()) {
      result_ = std::unexpected(other.error());
    } else {
      result_ = other.value();
    }
  }

  /// @brief Returns true if result contains a successful value.
  /// @return True if successful, false if error.
  inline bool hasValue() const { return result_.has_value(); }

  /// @brief Returns true if result contains an error.
  /// @return True if error, false if successful.
  inline bool hasError() const { return !result_.has_value(); }

  /// @brief Moves and returns the successful value.
  /// @return The successful value.
  inline T &&value() { return std::move(result_.value()); }

  /// @brief Returns the error message.
  /// @return The error message.
  inline const std::string &error() const { return result_.error(); }

  /// @brief Throws an exception if the result is an error.
  /// @return The successful value.
  inline T &&unwrap() {
    if (hasError()) {
      throw std::runtime_error(result_.error());
    }
    return std::move(result_.value());
  }

private:
  std::expected<T, std::string> result_; ///< Underlying expected result.
};

/// @class Result<void>
/// @brief A specialization of Result for void type, supporting multiple
/// combined results.
template <>
class [[nodiscard]] Result<void> {
public:
  /// @brief Constructs a successful result.
  Result() : statuses_{true}, errors_{} {}

  /// @brief Constructs an error result.
  Result(const std::string &error) : statuses_{false}, errors_{error} {}

  /// @brief Constructs an error result with move semantics.
  Result(const char *error) : statuses_{false}, errors_{std::string(error)} {}

  /// @brief Constructs an error result with move semantics.
  Result(std::string &&error) : statuses_{false}, errors_{std::move(error)} {}

  /// @brief Conversion constructor from Result<T> to Result<void>.
  /// Allows implicit conversion when error propagation is needed.
  template <typename U>
  Result(const Result<U> &other) {
    if (other.hasError()) {
      statuses_ = {false};
      errors_ = {other.error()};
    } else {
      statuses_ = {true};
      errors_ = {};
    }
  }

  /// @brief Combines two Result<void> instances.
  Result operator|(const Result &rhs) const {
    Result res;
    res.statuses_ = statuses_;
    res.errors_ = errors_;
    res.statuses_.insert(res.statuses_.end(), rhs.statuses_.begin(),
                         rhs.statuses_.end());
    res.errors_.insert(res.errors_.end(), rhs.errors_.begin(),
                       rhs.errors_.end());
    return res;
  }

  // @brief Assignmend operator for the combination of two Result<void> instances.
  // @param rhs The right-hand side Result<void> to combine.
  // @return The combined Result<void> instance.
  Result &operator|=(const Result &rhs) {
    statuses_.insert(statuses_.end(), rhs.statuses_.begin(), rhs.statuses_.end());
    errors_.insert(errors_.end(), rhs.errors_.begin(), rhs.errors_.end());
    return *this;
  }

  /// @brief Returns true if all combined results are successful.
  /// @return True if all successful, false otherwise.
  inline bool hasValue() const { return !hasError(); }

  /// @brief Returns true if any combined result is an error.
  /// @return True if any error exists, false otherwise.
  inline bool hasError() const {
    for (bool s : statuses_) {
      if (!s)
        return true;
    }
    return false;
  }

  /// @brief Returns a combined error message from all error results.
  /// @return Combined error message.
  inline std::string error() const {
    std::ostringstream oss;
    for (const auto &e : errors_) {
      if (!e.empty()) {
        if (oss.tellp() > 0)
          oss << "; ";
        oss << e;
      }
    }
    return oss.str();
  }

  /// @brief Throws an exception if any combined result is an error.
  inline void unwrap() {
    if (hasError()) {
      throw std::runtime_error(error());
    }
  }

private:
  std::vector<bool> statuses_;      ///< Statuses of combined results.
  std::vector<std::string> errors_; ///< Error messages of combined results.
};

} // namespace proc_world::utils
