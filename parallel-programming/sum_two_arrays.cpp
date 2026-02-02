#include <iostream>
#include <omp.h>

#define N 1000
#define chunk 100
#define show 10

void showArray(float *d);

int main() {
  std::cout << "Adding arrays in parallel using OpenMP!\n" << std::endl;
  float a[N], b[N], c[N];
  int i;

  for (i = 0; i < N; i++) {
    a[i] = i * 10;
    b[i] = (i + 3) * 3.7;
  }
  int chunks = chunk;

  #pragma omp parallel for \
    shared(a, b, c, chunks) private (i) \
    schedule(static, chunks)

  for (i = 0; i < N; i++)
    c[i] = a[i] + b[i];

  std::cout << "First " << show << " values of array a: " << std::endl;
  showArray(a);
  std::cout << "First " << show << " values of array b: " << std::endl;
  showArray(b);
  std::cout << "First " << show << " values of array c: " << std::endl;
  showArray(c);
}

void showArray(float *d) {
  for (int x = 0; x < show; x++) {
    if (x == show - 1)
      std::cout << d[x] << std::endl;
    else
      std::cout << d[x] << " - ";
  }
  std::cout << std::endl;
}