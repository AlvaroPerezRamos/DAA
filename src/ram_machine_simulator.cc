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
 * @file ram_machine_simulator.h
 * @brief 
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */
#include "ram_machine_simulator.h"

long long RamMachineSimulator::GetAccumulatorRegister() const {
  return accumulator_register_;
}

void RamMachineSimulator::SetAccumulatorRegister(long long value) {
  accumulator_register_ = value;
}

long long RamMachineSimulator::GetRegisterCellValue(size_t register_index, size_t cell_index) const {
  if (register_index >= register_memory_.size()) {
    throw std::out_of_range("Invalid register index");
  }
  if (cell_index >= register_memory_[register_index].size()) {
    throw std::out_of_range("Invalid cell index");
  }
  return register_memory_[register_index][cell_index];
}

void RamMachineSimulator::SetRegisterCellValue(size_t register_index, size_t cell_index, long long value) {
  if (register_index >= register_memory_.size()) {
    throw std::out_of_range("Invalid register index");
  }
  if (cell_index >= register_memory_[register_index].size()) {
    throw std::out_of_range("Invalid cell index");
  }
  register_memory_[register_index][cell_index] = value;
}

size_t RamMachineSimulator::GetProgramCounter() const {
  return program_counter_;
}

void RamMachineSimulator::SetProgramCounter(size_t new_pc) {
  program_counter_ = new_pc;
}


void RamMachineSimulator::AddInstruction(std::unique_ptr<IInstruction> instruction) {
  program_instructions_.push_back(std::move(instruction));
}

size_t RamMachineSimulator::GetProgramInstructionsCount() const {
  return program_instructions_.size();
}

void RamMachineSimulator::IncrementExecutedInstructionCount() {
  executed_instruction_count_++;
}

long long RamMachineSimulator::ReadFromInputTape() {
    if (input_tape_position_ >= input_tape_data_.size()) {
    throw std::runtime_error("Input tape is empty");
  }
  return input_tape_data_[input_tape_position_++];
}

void RamMachineSimulator::WriteToOutputTape(long long value) {
  output_tape_data_.push_back(value);
}
