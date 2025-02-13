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

#ifndef ASSEMBLER_VALIDATOR_H
#define ASSEMBLER_VALIDATOR_H

#include <fstream>
#include <iostream>
#include <memory>
#include <regex>
#include <string>
#include <vector>

/**
 * @brief Interfaz base para estrategias de validación.
 */
class ValidationStrategy {
 public:
  virtual bool validate(const std::string& line, int lineNumber) const = 0;
  virtual ~ValidationStrategy() = default;
};

/**
 * @brief Estrategia para verificar que no hay dos etiquetas en la misma línea.
 */
class NoTwoLabelsStrategy : public ValidationStrategy {
 public:
  bool validate(const std::string& line, int lineNumber) const override;
};

/**
 * @brief Estrategia para verificar que no hay dos instrucciones en la misma
 * línea.
 */
class NoTwoInstructionsStrategy : public ValidationStrategy {
 public:
  bool validate(const std::string& line, int lineNumber) const override;
};

/**
 * @brief Estrategia para verificar que no hay una instruccion seguida de una etiqueta
 */
class NoInstructiosLabelStrategy : public ValidationStrategy {
 public:
  bool validate(const std::string& line, int lineNumber) const override;
};

/**
 * @brief Clase para manejar las validaciones usando estrategias.
 */
class AssemblerValidator {
 private:
  std::vector<std::unique_ptr<ValidationStrategy>> strategies;

 public:
  void addStrategy(std::unique_ptr<ValidationStrategy> strategy) {
    strategies.push_back(std::move(strategy));
  }

  bool validate(const std::vector<std::string>& program) {
    for (size_t i = 0; i < program.size(); ++i) {
      for (const auto& strategy : strategies) {
        if (!strategy->validate(program[i], i + 1)) {
          return false;
        }
      }
    }
    return true;
  }
};

#endif  // ASSEMBLER_VALIDATOR_H
