// jump_validator.h
#pragma once
#include <iostream>
#include <regex>
#include <vector>

class JumpValidator {
 public:
  static bool checkJumpLabels(
      const std::vector<std::string>& program,
      const std::vector<std::pair<std::string, int>>& labels);
};