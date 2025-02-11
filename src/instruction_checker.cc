// InstructionChecker.cpp
#include "instruction_checker.h"

const std::regex kInstructionRegex(
    R"(^\s*(\w+:)?\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)(\s.*|$))");

bool InstructionChecker::isValidInstruction(const std::string& instruction) {
  return std::regex_match(instruction, kInstructionRegex);
}