#ifndef INSTRUCTION_CHECKER_H
#define INSTRUCTION_CHECKER_H

#include <regex>
#include <string>

/**
 * @brief Regural expression to check if an instruction is valid
 */
const std::regex kInstructionRegex(
    R"(^\s*(\w+:)?\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)(\s.*|$))");

/**
 * @brief Valida si la instruccion esta bien o mal escrita
 */
class InstructionChecker {
 public:
  static bool isValidInstruction(const std::string& instruction);
};

#endif  // INSTRUCTION_CHECKER_H