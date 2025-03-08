#ifndef MERGESORT_H
#define MERGESORT_H

#include <algorithm>
#include <vector>

#include "framework.h"

template <typename T>
class MergeSort : public Framework<std::vector<T>, std::vector<T>> {
 public:
  bool Small(const std::vector<T>& p) const override { return p.size() <= 1; }

  std::vector<T> SolveSmall(const std::vector<T>& p) const override {
    return p;
  }

  std::vector<std::vector<T>> Divide(const std::vector<T>& p,
                                     int tamanio) const override {
    int mid = p.size() / 2;
    return {{p.begin(), p.begin() + mid}, {p.begin() + mid, p.end()}};
  }

  std::vector<T> Combine(const std::vector<T>& s1,
                         const std::vector<T>& s2) const override {
    std::vector<T> result;
    std::merge(s1.begin(), s1.end(), s2.begin(), s2.end(),
               std::back_inserter(result));
    return result;
  }
};

#endif  // MERGESORT_H