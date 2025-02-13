#ifndef JUMP_VALIDATOR_H
#define JUMP_VALIDATOR_H

#include <iostream>
#include <regex>
#include <vector>

/**
 * @brief Regural expression to check if an instruction is a jump instruction
 * having a label
 */
// const std::regex kJumpRegex(R"(^\s*(JUMP|JGTZ|JZERO)\s+(\w+)\s*$)");

class JumpValidator {
 public:
  static bool checkJumpLabels(
      const std::vector<std::string>& program,
      const std::vector<std::pair<std::string, int>>& labels);
};

#endif  // JUMP_VALIDATOR_H