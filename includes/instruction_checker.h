#ifndef INSTRUCTION_CHECKER_H
#define INSTRUCTION_CHECKER_H

#include <regex>
#include <string>

class InstructionChecker {
 public:
  static bool isValidInstruction(const std::string& instruction);
};

#endif  // INSTRUCTION_CHECKER_H