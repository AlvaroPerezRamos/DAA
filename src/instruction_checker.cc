// InstructionChecker.cpp
#include "instruction_checker.h"

/**
 * @brief Check if a given instruction is valid
 * @param instruction instruction to be checked
 * @return true if the instruction is valid, false otherwise
 */
bool InstructionChecker::isValidInstruction(const std::string& instruction) {
  return std::regex_match(instruction, kInstructionRegex);
}