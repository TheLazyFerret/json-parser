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
  virtual ~JType() noexcept = default;
  virtual JTypeEnum type() const noexcept = 0;
};

struct JNumber : JType {
  // Special methods.
  explicit constexpr JNumber(long long v) noexcept : value(v) {}
  explicit constexpr JNumber(double v) noexcept : value(v) {}
  ~JNumber() noexcept override = default;
  
  // Normal methods.
  inline JTypeEnum type() const noexcept override { return JTypeEnum::Number; }

  // Attributes.
  std::variant<long long, double> value;
};

struct JString : JType {
  // Special methods.
  explicit constexpr JString(std::string_view v) : value(v) {}
  ~JString() noexcept override = default;

  // Normal methods.
  inline JTypeEnum type() const noexcept override { return JTypeEnum::String; }

  // Attributes.
  std::string value;
};

struct JObject : JType {
  // Special methods.
  ~JObject() noexcept override = default;
  // Normal methods.
  inline JTypeEnum type() const noexcept override { return JTypeEnum::Object; }

  // Attributes.
  std::map<std::string, std::unique_ptr<JType>> properties;
};

} // namespace json
