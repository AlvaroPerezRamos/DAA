// JumpValidator.cc
#include "jump_validator.h"

const std::regex kJumpRegex(R"(^\s*(JUMP|JGTZ|JZERO)\s+(\w+)\s*$)");

/**
 * @brief Check if all jump labels are defined in the program
 * @param program full instruction program
 * @param labels labels of the program, if exist
 * @return true if all jump labels are defined, false otherwise
 */
bool JumpValidator::checkJumpLabels(
    const std::vector<std::string>& program,
    const std::vector<std::pair<std::string, int>>& labels) {
  for (size_t i = 0; i < program.size(); i++) {
    std::smatch match;
    if (std::regex_search(program[i], match, kJumpRegex)) {
      std::string jumpLabel = match[2];
      // ⚠️ Error: El JUMP no tiene etiqueta destino
      if (jumpLabel.empty()) {
        std::cerr << "Compilation failed\n"
                  << "Error: Missing label after '" << match[1] << "' in line "
                  << i + 1 << "\n"
                  << "Instruction: " << program[i] << std::endl;
        return false;
      }

      bool labelExists = false;
      for (const auto& label : labels) {
        if (label.first == jumpLabel) {
          labelExists = true;
          break;
        }
      }

      // ⚠️ Error: La etiqueta no existe en la lista de etiquetas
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
