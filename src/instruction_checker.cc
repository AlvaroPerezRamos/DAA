// InstructionChecker.cpp
#include "instruction_checker.h"

/**
 * @brief Regural expression to check if an instruction is valid
 */
const std::regex kInstructionRegex(
    R"(^\s*(\w+:)?\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)(\s.*|$))");

/**
 * @brief Check if a given instruction is valid
 * @param instruction instruction to be checked
 * @return true if the instruction is valid, false otherwise
 */
bool InstructionChecker::isValidInstruction(const std::string& instruction) {
  return std::regex_match(instruction, kInstructionRegex);
}