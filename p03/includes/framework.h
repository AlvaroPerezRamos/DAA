#ifndef FRAMEWORK_H
#define FRAMEWORK_H

#include <chrono>
#include <string>
#include <vector>

template <typename Problema, typename Solucion>
class Framework {
 public:
  virtual ~Framework() = default;

  /**
   * @brief Check if the problem is small enough to be solved directly.
   * @param p Problem to be solved.
   * @return True if the problem is small enough, false otherwise.
   */
  virtual bool Small(const Problema& p) const = 0;

  /**
   * @brief Solve the problem directly.
   * @param p Problem to be solved.
   * @return Solution to the problem.
   */
  virtual Solucion SolveSmall(const Problema& p) const = 0;

  /**
   * @brief Divide the problem into subproblems.
   * @param p Problem to be divided.
   * @param tamanio Size of the problem.
   * @return Vector with the subproblems.
   */
  virtual std::vector<Problema> Divide(const Problema& p,
                                       int tamanio) const = 0;

  /**
   * @brief Combine the solutions of the subproblems.
   * @param s1 Solution of the first subproblem.
   * @param s2 Solution of the second subproblem.
   * @return Combined solution.
   */
  virtual Solucion Combine(const Solucion& s1, const Solucion& s2) const = 0;

  /**
   * @brief Solve the problem using Divide and Conquer.
   * @param p Problem to be solved.
   * @param tamanio Size of the problem.
   * @return Solution to the problem.
   */
  virtual Solucion Solve(const Problema& p, int tamanio) {
    if (Small(p)) {
      return SolveSmall(p);
    } else {
      std::vector<Problema> subproblemas = Divide(p, tamanio);
      Solucion s1 = Solve(subproblemas[0], tamanio / 2);
      Solucion s2 = Solve(subproblemas[1], tamanio / 2);
      return Combine(s1, s2);
    }
  }

  /**
   * @brief Get the recurrence relation of the algorithm.
   * @return Recurrence relation as a string.
   */
  virtual std::string Recurrence() const = 0;
};

#endif  // FRAMEWORK_H