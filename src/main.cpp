/// Main program file.

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <fstream>

#include "jparser/jparser.hpp"
#include "utf8_string.hpp"

std::string read_sequence(const std::string file) {
  std::ifstream filein(file);
  assert(filein.is_open());
  std::ostringstream ss;
  ss << filein.rdbuf();
  return ss.str();
}

int main(/* int argc, char** argv */) {
  const auto str = read_sequence("example.json");
  const utf8_string::UTF8String str8(str);
  const auto [a, _] = json::parse_object(str8, 0);
  a.print();
  std::cout << std::endl;
  return 0;
}
