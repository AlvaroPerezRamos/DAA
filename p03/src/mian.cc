/**
 * Framewore con el siguiente pseugo codigo
 *
 * Solve(Problema p, int tamaño) {
 *  if (Small(p))
 *    return SolveSmall(p)
 *  else {
 *    Problema m[] = Divide(p, tamaño)
 *    Solucion S1 = Solve(m[0], tamaño/2)
 *    Solucion S2 = Solve(m[1], tamaño/2)
 *    Solucion S = Combine(S1, S2)
 *    return S
 *  }
 * }
 * 
 * Para el merge sort y quick sort
 * 
 * probelma para torres de hanoi, para ordenacion Problema = vector<int> Solucion = vector<int>,
 * pero para torres de hanoi Problema = int Solucion = void
 * 
 * tempplate para problemas y busqeuda binara u otras
 */