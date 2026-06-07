//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// cat.cpp
//
// Code generation for function 'cat'
//

// Include files
#include "cat.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

// Function Definitions
namespace coder {
void cat(const array<double, 2U> &varargin_1,
         const array<double, 2U> &varargin_2, array<double, 2U> &y)
{
  array<double, 2U> b_f1;
  array<double, 2U> f1;
  int i;
  int loop_ub;
  y.set_size(varargin_1.size(0) + varargin_2.size(0), varargin_1.size(1));
  f1.set_size(varargin_1.size(0), varargin_1.size(1));
  loop_ub = varargin_1.size(0) * varargin_1.size(1);
  for (i = 0; i < loop_ub; i++) {
    f1[i] = varargin_1[i];
  }
  b_f1.set_size(varargin_2.size(0), varargin_2.size(1));
  loop_ub = varargin_2.size(0) * varargin_2.size(1);
  for (i = 0; i < loop_ub; i++) {
    b_f1[i] = varargin_2[i];
  }
  i = varargin_1.size(1);
  for (int k{0}; k < i; k++) {
    int b_k;
    loop_ub = f1.size(0);
    for (int j{0}; j < loop_ub; j++) {
      y[j + y.size(0) * k] = f1[j + f1.size(0) * k];
    }
    if (f1.size(0) - 1 < 0) {
      b_k = -1;
    } else {
      b_k = f1.size(0) + -1;
    }
    loop_ub = b_f1.size(0);
    for (int j{0}; j < loop_ub; j++) {
      y[((b_k + j) + y.size(0) * k) + 1] = b_f1[j + b_f1.size(0) * k];
    }
  }
}

} // namespace coder

// End of code generation (cat.cpp)
