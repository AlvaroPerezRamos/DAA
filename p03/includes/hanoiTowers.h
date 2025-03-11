#ifndef HANOITOWERS_H
#define HANOITOWERS_H

#include <string>
#include <vector>

#include "framework.h"

class HanoiTowers : public Framework<int, std::vector<std::string>> {
 public:
  HanoiTowers(char origen, char destino, char auxiliar, int numDiscos);

  bool Small(const int& n) const override;
  std::vector<std::string> SolveSmall(const int& n) const override;
  std::vector<int> Divide(const int& n, int tamanio) const override;
  std::vector<std::string> Combine(
      const std::vector<std::string>& s1,
      const std::vector<std::string>& s2) const override;
  std::vector<std::string> Solve(const int& n, int tamanio) override;
  std::string Recurrence() const override;

 private:
  char origen_, destino_, auxiliar_;
  int numDiscos_;

  std::string MoveDisk(char from, char to) const;
};

// #include "hanoiTowers.h"

// Constructor
HanoiTowers::HanoiTowers(char origen, char destino, char auxiliar,
                         int numDiscos)
    : origen_(origen),
      destino_(destino),
      auxiliar_(auxiliar),
      numDiscos_(numDiscos) {}

// Caso base: cuando solo hay un disco
bool HanoiTowers::Small(const int& n) const { return n == 1; }

// Resolver el caso base (un solo disco)
std::vector<std::string> HanoiTowers::SolveSmall(const int& n) const {
  (void)n;  // Evitar advertencias de "unused parameter"
  return {MoveDisk(origen_, destino_)};
}

// Algoritmo de Torres de Hanói
std::vector<std::string> HanoiTowers::Solve(const int& n, int tamanio) {
  (void)tamanio;  // Evitar advertencias de "unused parameter"
  std::vector<std::string> movimientos;

  if (Small(n)) {
    return SolveSmall(n);
  } else {
    // Mover n-1 discos de origen a auxiliar usando destino como apoyo
    HanoiTowers subProblema1(origen_, auxiliar_, destino_, n - 1);
    std::vector<std::string> s1 = subProblema1.Solve(n - 1, tamanio);

    // Mover el disco más grande de origen a destino
    movimientos = s1;
    movimientos.push_back(MoveDisk(origen_, destino_));

    // Mover n-1 discos de auxiliar a destino usando origen como apoyo
    HanoiTowers subProblema2(auxiliar_, destino_, origen_, n - 1);
    std::vector<std::string> s2 = subProblema2.Solve(n - 1, tamanio);

    // Combinar los resultados
    movimientos.insert(movimientos.end(), s2.begin(), s2.end());
  }

  return movimientos;
}

// Implementación de Divide: solo divide si n > 1
std::vector<int> HanoiTowers::Divide(const int& p, int tamanio) const {
  (void)tamanio;  // Evitar advertencias de "unused parameter"
  if (p > 1) {
    return {p - 1};  // Reduce el problema en uno
  }
  return {};
}

// Implementación de Combine: Une los movimientos generados por los subproblemas
std::vector<std::string> HanoiTowers::Combine(
    const std::vector<std::string>& s1,
    const std::vector<std::string>& s2) const {
  std::vector<std::string> resultado = s1;
  resultado.insert(resultado.end(), s2.begin(), s2.end());
  return resultado;
}

// Retorna la ecuación de recurrencia del problema
std::string HanoiTowers::Recurrence() const { return "T(n) = 2T(n-1) + O(1)"; }

// Función auxiliar para mover un disco
std::string HanoiTowers::MoveDisk(char from, char to) const {
  return "Mover disco de " + std::string(1, from) + " a " + std::string(1, to);
}

#endif  // HANOITOWERS_H