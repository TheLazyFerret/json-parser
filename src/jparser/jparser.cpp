//! Unit implementation template.

#include "./jparser.hpp"
#include "jtypes/jtypes.hpp"
#include "utf8_string.hpp"
#include "utf8_symbol.hpp"

#include <charconv>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <system_error>
#include <utility>

using namespace json;
using namespace json::constants;
using namespace utf8_string;

/// Return true if a symbol is a json whitespace.
bool json::is_whitespace(UTF8Symbol symbol) noexcept {
  return (symbol == constants::SPACE) || (symbol == constants::ENDLINE) || (symbol == constants::CARRY_RET) ||
         (symbol == constants::TAB);
}

bool json::is_number(UTF8Symbol symbol) noexcept {
  return (symbol == UTF8Symbol('0')) || (symbol == UTF8Symbol('1')) || (symbol == UTF8Symbol('2')) ||
         (symbol == UTF8Symbol('3')) || (symbol == UTF8Symbol('4')) || (symbol == UTF8Symbol('5')) ||
         (symbol == UTF8Symbol('6')) || (symbol == UTF8Symbol('7')) || (symbol == UTF8Symbol('8')) ||
         (symbol == UTF8Symbol('9'));
}

/// Return the next position where there is not a whitespace or -1 if error.
size_t json::skip_whitespaces(const UTF8String& str, size_t pos) {
  for (size_t i = pos; i < str.size(); ++i) {
    if (is_whitespace(str[i])) {
      continue;
    } else {
      return i;
    }
  }
  throw std::runtime_error("Couldn't find the next significant symbol.");
}

/// Parse a json string. Return the next position where it finished, or -1 if error.
std::pair<JString, size_t> json::parse_string(const UTF8String& str, size_t pos) {
  pos += 1;
  UTF8String buf;
  while (pos < str.size()) {
    const auto symbol = str[pos];
    if (symbol == constants::STR_DEL) {
      return std::make_pair(JString(buf.to_string()), pos);
    }
    buf.push_back(symbol);
    ++pos;
  }
  throw(std::runtime_error("Couldn't find the end of the string."));
}

/// Parse a json number. For now it only parses natural numbers.
/// Return the next position where it finished.
std::pair<JNumber, size_t> json::parse_number(const UTF8String& str, size_t pos) {
  UTF8String buf;
  bool float_flag = false;
  while (pos < str.size()) {
    const auto symbol = str[pos];
    const bool is_number_eval = is_number(symbol);
    if (!is_number_eval && symbol == DOT && float_flag == false) {
      float_flag = true;
    } else if (!is_number_eval) {
      break;
    }
    buf.push_back(symbol);
    ++pos;
  }
  const std::string aux = buf.to_string();
  if (float_flag) {
    double value = 0.0;
    const auto conversion_value = std::from_chars(aux.data(), aux.data() + aux.length(), value);
    if (conversion_value.ec != std::errc() || conversion_value.ptr != (aux.data() + aux.length())) {
      throw std::runtime_error("Error converting to number the buffer");
    }
    return std::make_pair(JNumber(value), pos - 1);
  } else {
    long long value = 0;
    const auto conversion_value = std::from_chars(aux.data(), aux.data() + aux.length(), value);
    if (conversion_value.ec != std::errc() || conversion_value.ptr != (aux.data() + aux.length())) {
      throw std::runtime_error("Error converting to number the buffer");
    }
    return std::make_pair(JNumber(value), pos - 1);
  }
}

/// Parse a json object.
std::pair<JObject, size_t> json::parse_object(const UTF8String& str, size_t pos) {
  if (str[pos] != L_CURLY) {
    throw std::runtime_error("Error Object does not start with '{'");
  }
  JObject object;
  while (pos < str.size()) {
    ++pos;
    pos = skip_whitespaces(str, pos);
    if (str[pos] == R_CURLY) {
      break;
    } else if (str[pos] != STR_DEL) {
      throw std::runtime_error("Error parsing object, did not found '\"' neither '{'");
    }
    // Parse key.
    const auto key_result = parse_string(str, pos);
    pos = key_result.second;
    const std::string key = key_result.first.value;
    // Parse colon.
    ++pos;
    pos = skip_whitespaces(str, pos);
    if (str[pos] != COLON) {
      throw std::runtime_error("Error parsing object, did not found ':'");
    }
    // Parse value.
    ++pos;
    pos = skip_whitespaces(str, pos);
    if (str[pos] == STR_DEL) {
      // Parse string.
      const auto value_result = parse_string(str, pos);
      pos = value_result.second;
      std::unique_ptr<JType> value = std::make_unique<JString>(value_result.first);
      object.properties.insert({key, std::move(value)});
    } else if (is_number(str[pos])) {
      // Parse number.
      const auto value_result = parse_number(str, pos);
      pos = value_result.second;
      std::unique_ptr<JType> value = std::make_unique<JNumber>(value_result.first);
      object.properties.insert({key, std::move(value)});
    } else if (str[pos] == L_CURLY) {
      // Parse object.
      auto value_result = parse_object(str, pos);
      pos = value_result.second;
      std::unique_ptr<JType> value = std::make_unique<JObject>(std::move(value_result.first));
      object.properties.insert({key, std::move(value)});
    }
    ++pos;
    pos = skip_whitespaces(str, pos);
    if (str[pos] == R_CURLY) {
      break;
    } else if (str[pos] != COMMA) {
      throw std::runtime_error("Error parsing object, did not found '}' neither ','");
    }
  }
  return std::make_pair(std::move(object), pos);
}
