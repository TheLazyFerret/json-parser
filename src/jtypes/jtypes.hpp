//! Json value types representation.

#pragma once

#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <variant>

namespace json {

enum class JTypeEnum { String, Number, Boolean, Null, Array, Object };

struct JType {
  virtual ~JType() noexcept = default; /// Destructor.
  virtual JTypeEnum type() const noexcept = 0;
};

struct JNumber : JType {
  // Special methods.
  JNumber() = default;                          /// Default constructor.
  JNumber(const JNumber&) = default;            /// Copy constructor.
  JNumber& operator=(const JNumber&) = default; /// Copy assignment.
  JNumber(JNumber&&) = default;                 /// Move constructor.
  JNumber& operator=(JNumber&&) = default;      /// Move assignment.
  ~JNumber() noexcept override = default;       /// Destructor.

  explicit constexpr JNumber(long long v) noexcept : value(v) {}
  explicit constexpr JNumber(double v) noexcept : value(v) {}

  // Normal methods.
  inline JTypeEnum type() const noexcept override { return JTypeEnum::Number; }

  // Attributes.
  std::variant<long long, double> value;
};

struct JString : JType {
  // Special methods.
  JString() = default;                          /// Default constructor.
  JString(const JString&) = default;            /// Copy constructor.
  JString& operator=(const JString&) = default; /// Copy assignment.
  JString(JString&&) = default;                 /// Move constructor.
  JString& operator=(JString&&) = default;      /// Move assignment.
  ~JString() noexcept override = default;       /// Destructor.

  explicit constexpr JString(std::string_view v) : value(v) {}

  // Normal methods.
  inline JTypeEnum type() const noexcept override { return JTypeEnum::String; }

  // Attributes.
  std::string value;
};

struct JObject : JType {
  // Special methods.
  JObject() = default;                         /// Default constructor.
  JObject(const JObject&) = delete;            /// Copy constructor.
  JObject& operator=(const JObject&) = delete; /// Copy assignment.
  JObject(JObject&&) = default;                /// Move constructor.
  JObject& operator=(JObject&&) = default;     /// Move assignment.

  ~JObject() noexcept override = default; /// Destructor.
  // Normal methods.
  inline JTypeEnum type() const noexcept override { return JTypeEnum::Object; }

  // Attributes.
  std::map<std::string, std::unique_ptr<JType>> properties;
};

} // namespace json
