//! Unit implementation template.

#include "./jparser.hpp"
#include "utf8_string.hpp"

#include <cstdlib>
#include <string_view>
#include <cassert>
#include <iostream>

using namespace jparser;
using namespace jparser::constants;
using namespace utf8_string;

void jparser::parse_root(std::string_view src) {
  const UTF8String str(src);
  size_t pos = 0;
  pos = skip_spaces(str, pos);
  assert(str[pos] == L_CURLY);
  pos += 1;
  // Loop through all the json object.
  while (str[pos] != R_CURLY) {
    pos = skip_spaces(str, pos);
    std::cout << str[pos];
    ++pos;
  }
}

std::int64_t jparser::skip_spaces(const UTF8String& str, size_t pos) {
  size_t i = pos;
  while (i < str.size()) {
    if (str[i] == SPACE || str[i] == ENDLINE) {
      ++i;
    } else {
      return static_cast<std::int64_t>(i);
    }
  }
  // Error handling.
  return -1;
}
