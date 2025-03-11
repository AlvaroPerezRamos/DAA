#ifndef BINARYSEARCH_H
#define BINARYSEARCH_H

#include <vector>

#include "framework.h"

template <typename T>
class BinarySearch : public Framework<std::vector<T>, int> {
 public:
  BinarySearch(T target) : target_(target) {}

  bool Small(const std::vector<T>& p) const override { return p.size() <= 1; }

  int SolveSmall(const std::vector<T>& p) const override {
    if (!p.empty() && p[0] == target_) {
      return 0;  // Return the index of the target
    }
    return -1;  // Target not found
  }

  std::vector<std::vector<T>> Divide(const std::vector<T>& p,
                                     int tamanio) const override {
    (void)tamanio;  // Evitar advertencias de "unused parameter"
    int mid = p.size() / 2;
    std::vector<T> left(p.begin(), p.begin() + mid);
    std::vector<T> right(p.begin() + mid, p.end());
    return {left, right};
  }

  int Combine(const int& s1, const int& s2) const override {
    if (s1 != -1) {
      return s1;  // Return the index of the target
    } else {
      return s2;  // Return the index of the target
    }
  }

  std::string Recurrence() const override { return "T(n) <= T(n/2) + O(1)"; }
  
 private:
  T target_;  // Element to search for
};

#endif  // BINARYSEARCH_H