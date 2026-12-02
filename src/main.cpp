/// Main program file.

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <fstream>

#include "jparser/jparser.hpp"

std::string read_sequence(const std::string file) {
  std::ifstream filein(file);
  assert(filein.is_open());
  std::ostringstream ss;
  ss << filein.rdbuf();
  return ss.str();
}

int main(/* int argc, char** argv */) {
  const auto str = read_sequence("example.json");
  jparser::parse_root(str);
  return 0;
}
