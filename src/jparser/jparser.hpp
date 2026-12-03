//! Unit header file template.

#pragma once

#include <string_view>

#include "jtypes/jtypes.hpp"
#include "utf8_string.hpp"
#include "utf8_symbol.hpp"

namespace json {

namespace constants {

// Whitespace symbols
constexpr auto SPACE = utf8_string::UTF8Symbol(' ');
constexpr auto ENDLINE = utf8_string::UTF8Symbol('\n');
constexpr auto CARRY_RET = utf8_string::UTF8Symbol('\r');
constexpr auto TAB = utf8_string::UTF8Symbol('\t');

constexpr auto L_CURLY = utf8_string::UTF8Symbol('{');
constexpr auto R_CURLY = utf8_string::UTF8Symbol('}');
constexpr auto L_SQUARE = utf8_string::UTF8Symbol('[');
constexpr auto R_SQUARE = utf8_string::UTF8Symbol(']');
constexpr auto STR_DEL = utf8_string::UTF8Symbol('"');
constexpr auto COLON = utf8_string::UTF8Symbol(':');
constexpr auto COMMA = utf8_string::UTF8Symbol(',');
constexpr auto DOT = utf8_string::UTF8Symbol('.');

} // namespace constants

bool is_whitespace(utf8_string::UTF8Symbol symbol) noexcept;
bool is_number(utf8_string::UTF8Symbol symbol) noexcept;

std::unique_ptr<JType> parse_root(std::string_view);

std::pair<JString, size_t> parse_string(const utf8_string::UTF8String&, size_t);
std::pair<JNumber, size_t> parse_number(const utf8_string::UTF8String&, size_t);
std::pair<JObject, size_t> parse_object(const utf8_string::UTF8String&, size_t);

size_t skip_whitespaces(const utf8_string::UTF8String&, size_t);

} // namespace json