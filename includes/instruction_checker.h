#pragma once
#include <regex>
#include <string>

class InstructionChecker {
 public:
  static bool isValidInstruction(const std::string& instruction);
};
