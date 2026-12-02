//! Unit header file template.

#pragma once

#include <cstdint>
#include <string_view>

#include "utf8_string.hpp"
#include "utf8_symbol.hpp"

namespace jparser {

namespace constants {

constexpr auto SPACE = utf8_string::UTF8Symbol(' ');
constexpr auto ENDLINE = utf8_string::UTF8Symbol('\n');
constexpr auto L_CURLY = utf8_string::UTF8Symbol('{');
constexpr auto R_CURLY = utf8_string::UTF8Symbol('}');
constexpr auto L_SQUARE = utf8_string::UTF8Symbol('[');
constexpr auto R_SQUARE = utf8_string::UTF8Symbol(']');

} // namespace constants

void parse_root(std::string_view);
std::int64_t skip_spaces(const utf8_string::UTF8String&, size_t);

} // namespace jparser
