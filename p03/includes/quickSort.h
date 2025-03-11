#ifndef QUICKSORT_H
#define QUICKSORT_H

#include <vector>

#include "framework.h"

template <typename T>
class QuickSort : public Framework<std::vector<T>, std::vector<T>> {
 public:
  bool Small(const std::vector<T>& p) const override { return p.size() <= 1; }

  std::vector<T> SolveSmall(const std::vector<T>& p) const override {
    return p;
  }

  std::vector<std::vector<T>> Divide(const std::vector<T>& p,
                                     int tamanio) const override {
    (void)tamanio;  // Evitar advertencias de "unused parameter"
    if (p.empty()) return {{}, {}};

    int pivot = p[p.size() / 2];
    std::vector<T> left, right;

    for (size_t i = 0; i < p.size(); i++) {
      if (i != p.size() / 2) {
        if (p[i] < pivot)
          left.push_back(p[i]);
        else
          right.push_back(p[i]);
      }
    }

    return {left, right, {pivot}};
  }

  std::vector<T> Combine(const std::vector<T>& s1,
                         const std::vector<T>& s2) const override {
    std::vector<T> result = s1;
    result.insert(result.end(), s2.begin(), s2.end());
    return result;
  }

  std::vector<T> Solve(const std::vector<T>& p, int tamanio) override {
    (void)tamanio;  // Evitar advertencias de "unused parameter"
    if (Small(p)) {
      return SolveSmall(p);
    } else {
      std::vector<std::vector<T>> subproblemas = Divide(p, tamanio);
      std::vector<T> s1 = Solve(subproblemas[0], tamanio / 2);
      std::vector<T> s2 = Solve(subproblemas[1], tamanio / 2);
      s1.push_back(subproblemas[2][0]);  // Add the pivot
      return Combine(s1, s2);
    }
  }

  std::string Recurrence() const override {
    return "T(n) <= T(n/2) + T(n/2) + O(n)";
  }
};

#endif  // QUICKSORT_H