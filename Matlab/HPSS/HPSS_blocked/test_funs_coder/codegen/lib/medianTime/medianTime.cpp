//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// medianTime.cpp
//
// Code generation for function 'medianTime'
//

// Include files
#include "medianTime.h"
#include "quickselect.h"
#include "rt_nonfinite.h"
#include <cmath>

// Function Definitions
void medianTime(const double matrix[18432], double med[1024])
{
  int a__3;
  int ilast;
  int k;
  for (int j{0}; j < 1024; j++) {
    double xv[18];
    for (k = 0; k < 18; k++) {
      xv[k] = matrix[j + (k << 10)];
    }
    k = 0;
    int exitg1;
    do {
      exitg1 = 0;
      if (k < 18) {
        if (std::isnan(xv[k])) {
          med[j] = rtNaN;
          exitg1 = 1;
        } else {
          k++;
        }
      } else {
        double m;
        m = coder::internal::quickselect(xv, 10, 18, k, ilast);
        med[j] = m;
        if (k > 9) {
          double b;
          b = coder::internal::quickselect(xv, 9, ilast - 1, k, a__3);
          if (((m < 0.0) != (b < 0.0)) || std::isinf(m)) {
            med[j] = (m + b) / 2.0;
          } else {
            med[j] = m + (b - m) / 2.0;
          }
        }
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  }
}

// End of code generation (medianTime.cpp)
