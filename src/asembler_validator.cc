/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Diseño y Análisis de Algoritmos
 * Curso: 3º
 * Práctica 2: Experimentación y complejidad computacional
 *
 * @authors
 *   Gerard Antony Caramazza Vilá <alu0101229775@ull.edu.es>
 *   Álvaro Pérez Ramos <alu0101574042@ull.edu.es>
 *
 * @date 04/02/2025
 *
 * @file AssemblerValidator.h
 * @brief Define clases y estrategias para validar código ensamblador.
 *
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */
#include "asembler_validator.h"

bool NoTwoLabelsStrategy::validate(const std::string& line,
                                   int lineNumber) const {
  std::regex labelRegex(R"(^\s*([A-Za-z_]\w*):\s*(.*)?)");
  std::smatch match;
  if (std::regex_match(line, match, labelRegex) &&
      match[2].str().find(":") != std::string::npos) {
    std::cerr << "Error en línea " << lineNumber
              << ": Más de una etiqueta en la misma línea.\n";
    std::cerr << "Instruccion: " << line << std::endl;
    return false;
  }
  return true;
}

bool NoTwoInstructionsStrategy::validate(const std::string& line,
                                         int lineNumber) const {
  std::regex instructionRegex(
      R"(\b(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)\b)");
  std::sregex_iterator iter(line.begin(), line.end(), instructionRegex);
  std::sregex_iterator end;
  if (std::distance(iter, end) > 1) {
    std::cerr << "Error en línea " << lineNumber
              << ": Más de una instrucción en la misma línea.\n";
    std::cerr << "Instruccion: " << line << std::endl;
    return false;
  }
  return true;
}

bool NoInstructiosLabelStrategy::validate(const std::string& line,
                                          int lineNumber) const {
  std::regex instructionLabel(
      R"(^\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)\s+[A-Za-z_]\w*:.*$)");
  std::smatch match;

  if (std::regex_match(line, match, instructionLabel)) {
    std::cerr << "Error en línea " << lineNumber
              << ": Instrucción seguida de una etiqueta.\n";
    std::cerr << "Instruccion: " << line << std::endl;
    return false;
  }

  return true;
}