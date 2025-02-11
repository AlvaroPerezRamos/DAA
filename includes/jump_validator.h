#ifndef JUMP_VALIDATOR_H
#define JUMP_VALIDATOR_H

#include <iostream>
#include <regex>
#include <vector>

class JumpValidator {
 public:
  static bool checkJumpLabels(
      const std::vector<std::string>& program,
      const std::vector<std::pair<std::string, int>>& labels);
};

#endif  // JUMP_VALIDATOR_H