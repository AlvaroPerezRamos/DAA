// JumpValidator.cc
#include "jump_validator.h"

const std::regex kJumpRegex(R"(^\s*(JUMP|JGTZ|JZERO)\s+(\w+)\s*$)");

bool JumpValidator::checkJumpLabels(
    const std::vector<std::string>& program,
    const std::vector<std::pair<std::string, int>>& labels) {
  for (size_t i = 0; i < program.size(); i++) {
    std::smatch match;
    if (std::regex_search(program[i], match, kJumpRegex)) {
      std::string jumpLabel = match[2];
      bool labelExists = false;
      for (const auto& label : labels) {
        if (label.first == jumpLabel) {
          labelExists = true;
          break;
        }
      }
      if (!labelExists) {
        std::cerr << "Compilation failed\n"
                  << "Error: Undefined label '" << jumpLabel << "' in line "
                  << i + 1 << "\n"
                  << "Instruction: " << program[i] << std::endl;
        return false;
      }
    }
  }
  return true;
}