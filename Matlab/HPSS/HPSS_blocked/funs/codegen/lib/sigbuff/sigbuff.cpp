//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// sigbuff.cpp
//
// Code generation for function 'sigbuff'
//

// Include files
#include "sigbuff.h"
#include "cat.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <cmath>

// Function Declarations
static void times(coder::array<double, 3U> &in1,
                  const coder::array<double, 3U> &in2);

// Function Definitions
static void times(coder::array<double, 3U> &in1,
                  const coder::array<double, 3U> &in2)
{
  coder::array<double, 3U> b_in1;
  int aux_0_2;
  int aux_1_2;
  int b_loop_ub;
  int c_loop_ub;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_0_2;
  int stride_1_0;
  int stride_1_1;
  int stride_1_2;
  if (in2.size(0) == 1) {
    loop_ub = in1.size(0);
  } else {
    loop_ub = in2.size(0);
  }
  if (in2.size(1) == 1) {
    b_loop_ub = in1.size(1);
  } else {
    b_loop_ub = in2.size(1);
  }
  if (in2.size(2) == 1) {
    c_loop_ub = in1.size(2);
  } else {
    c_loop_ub = in2.size(2);
  }
  b_in1.set_size(loop_ub, b_loop_ub, c_loop_ub);
  stride_0_0 = (in1.size(0) != 1);
  stride_0_1 = (in1.size(1) != 1);
  stride_0_2 = (in1.size(2) != 1);
  stride_1_0 = (in2.size(0) != 1);
  stride_1_1 = (in2.size(1) != 1);
  stride_1_2 = (in2.size(2) != 1);
  aux_0_2 = 0;
  aux_1_2 = 0;
  for (int i{0}; i < c_loop_ub; i++) {
    int aux_0_1;
    int aux_1_1;
    aux_0_1 = 0;
    aux_1_1 = 0;
    for (int i1{0}; i1 < b_loop_ub; i1++) {
      for (int i2{0}; i2 < loop_ub; i2++) {
        b_in1[(i2 + b_in1.size(0) * i1) + b_in1.size(0) * b_in1.size(1) * i] =
            in1[(i2 * stride_0_0 + in1.size(0) * aux_0_1) +
                in1.size(0) * in1.size(1) * aux_0_2] *
            in2[(i2 * stride_1_0 + in2.size(0) * aux_1_1) +
                in2.size(0) * in2.size(1) * aux_1_2];
      }
      aux_1_1 += stride_1_1;
      aux_0_1 += stride_0_1;
    }
    aux_1_2 += stride_1_2;
    aux_0_2 += stride_0_2;
  }
  in1.set_size(b_in1.size(0), b_in1.size(1), b_in1.size(2));
  loop_ub = b_in1.size(2);
  for (int i{0}; i < loop_ub; i++) {
    b_loop_ub = b_in1.size(1);
    for (int i1{0}; i1 < b_loop_ub; i1++) {
      c_loop_ub = b_in1.size(0);
      for (int i2{0}; i2 < c_loop_ub; i2++) {
        in1[(i2 + in1.size(0) * i1) + in1.size(0) * in1.size(1) * i] =
            b_in1[(i2 + b_in1.size(0) * i1) +
                  b_in1.size(0) * b_in1.size(1) * i];
      }
    }
  }
}

void sigbuff(const coder::array<double, 2U> &b_signal,
             const coder::array<double, 2U> &buff_sig, double dim,
             coder::array<double, 2U> &buffered_signal)
{
  coder::array<double, 3U> c_buffered_signal;
  coder::array<double, 3U> comp_mat;
  coder::array<double, 2U> b_buffered_signal;
  coder::array<double, 2U> r;
  coder::array<double, 2U> r1;
  coder::array<double, 1U> b_comp_mat;
  coder::array<boolean_T, 3U> idx;
  int i;
  int iy;
  int k0;
  int loop_ub_tmp;
  //  SIGBUFF This function creates a matrix or vector which adds the
  //  newest entry to the buffer, and deletes the oldest one
  if (dim == 1.0) {
    coder::cat(buff_sig, b_signal, b_buffered_signal);
    c_buffered_signal.set_size(b_buffered_signal.size(0),
                               b_buffered_signal.size(1), 1);
    iy = b_buffered_signal.size(0) * b_buffered_signal.size(1);
    for (i = 0; i < iy; i++) {
      c_buffered_signal[i] = b_buffered_signal[i];
    }
    r.set_size(static_cast<int>(static_cast<short>(b_signal.size(0))),
               static_cast<int>(static_cast<short>(b_signal.size(1))));
    iy = static_cast<short>(b_signal.size(0)) *
         static_cast<short>(b_signal.size(1));
    for (i = 0; i < iy; i++) {
      r[i] = rtNaN;
    }
    r1.set_size(static_cast<int>(static_cast<short>(buff_sig.size(0))),
                static_cast<int>(static_cast<short>(buff_sig.size(1))));
    iy = static_cast<short>(buff_sig.size(0)) *
         static_cast<short>(buff_sig.size(1));
    for (i = 0; i < iy; i++) {
      r1[i] = 1.0;
    }
    coder::cat(r, r1, b_buffered_signal);
    comp_mat.set_size(b_buffered_signal.size(0), b_buffered_signal.size(1), 1);
    iy = b_buffered_signal.size(0) * b_buffered_signal.size(1);
    for (i = 0; i < iy; i++) {
      comp_mat[i] = b_buffered_signal[i];
    }
  } else if (dim == 2.0) {
    b_buffered_signal.set_size(buff_sig.size(0), buff_sig.size(1));
    loop_ub_tmp = buff_sig.size(0) * buff_sig.size(1);
    for (i = 0; i < loop_ub_tmp; i++) {
      b_buffered_signal[i] = buff_sig[i];
    }
    b_buffered_signal.set_size(buff_sig.size(0),
                               buff_sig.size(1) + b_signal.size(1));
    i = b_signal.size(0) * b_signal.size(1);
    for (int j{0}; j < i; j++) {
      b_buffered_signal[loop_ub_tmp + j] = b_signal[j];
    }
    c_buffered_signal.set_size(b_buffered_signal.size(0),
                               b_buffered_signal.size(1), 1);
    iy = b_buffered_signal.size(0) * b_buffered_signal.size(1);
    for (i = 0; i < iy; i++) {
      c_buffered_signal[i] = b_buffered_signal[i];
    }
    b_buffered_signal.set_size(
        static_cast<int>(static_cast<short>(b_signal.size(0))),
        static_cast<int>(static_cast<short>(b_signal.size(1))));
    loop_ub_tmp = static_cast<short>(b_signal.size(0)) *
                  static_cast<short>(b_signal.size(1));
    for (i = 0; i < loop_ub_tmp; i++) {
      b_buffered_signal[i] = rtNaN;
    }
    b_buffered_signal.set_size(
        static_cast<int>(static_cast<short>(b_signal.size(0))),
        static_cast<short>(b_signal.size(1)) +
            static_cast<short>(buff_sig.size(1)));
    i = static_cast<short>(buff_sig.size(0)) *
        static_cast<short>(buff_sig.size(1));
    for (int j{0}; j < i; j++) {
      b_buffered_signal[loop_ub_tmp + j] = 1.0;
    }
    comp_mat.set_size(b_buffered_signal.size(0), b_buffered_signal.size(1), 1);
    iy = b_buffered_signal.size(0) * b_buffered_signal.size(1);
    for (i = 0; i < iy; i++) {
      comp_mat[i] = b_buffered_signal[i];
    }
  } else if (dim == 3.0) {
    comp_mat.set_size(buff_sig.size(0), buff_sig.size(1), 2);
    i = buff_sig.size(0) * buff_sig.size(1);
    for (int j{0}; j < i; j++) {
      comp_mat[j] = buff_sig[j];
    }
    if (i - 1 < 0) {
      iy = -1;
    } else {
      iy = i + -1;
    }
    k0 = b_signal.size(0) * b_signal.size(1);
    for (int j{0}; j < k0; j++) {
      comp_mat[(iy + j) + 1] = b_signal[j];
    }
    c_buffered_signal.set_size(comp_mat.size(0), comp_mat.size(1), 2);
    iy = i * 2;
    for (i = 0; i < iy; i++) {
      c_buffered_signal[i] = comp_mat[i];
    }
    comp_mat.set_size(static_cast<int>(static_cast<short>(b_signal.size(0))),
                      static_cast<int>(static_cast<short>(b_signal.size(1))),
                      2);
    i = static_cast<short>(b_signal.size(0)) *
        static_cast<short>(b_signal.size(1));
    for (int j{0}; j < i; j++) {
      comp_mat[j] = rtNaN;
    }
    if (i - 1 < 0) {
      iy = -1;
    } else {
      iy = i + -1;
    }
    i = static_cast<short>(buff_sig.size(0)) *
        static_cast<short>(buff_sig.size(1));
    for (int j{0}; j < i; j++) {
      comp_mat[(iy + j) + 1] = 1.0;
    }
  }
  if ((c_buffered_signal.size(0) == comp_mat.size(0)) &&
      (c_buffered_signal.size(1) == comp_mat.size(1)) &&
      (c_buffered_signal.size(2) == comp_mat.size(2))) {
    iy = c_buffered_signal.size(0) * c_buffered_signal.size(1) *
         c_buffered_signal.size(2);
    for (i = 0; i < iy; i++) {
      c_buffered_signal[i] = c_buffered_signal[i] * comp_mat[i];
    }
  } else {
    times(c_buffered_signal, comp_mat);
  }
  idx.set_size(c_buffered_signal.size(0), c_buffered_signal.size(1),
               c_buffered_signal.size(2));
  loop_ub_tmp = c_buffered_signal.size(0) * c_buffered_signal.size(1) *
                c_buffered_signal.size(2);
  for (i = 0; i < loop_ub_tmp; i++) {
    idx[i] = std::isnan(c_buffered_signal[i]);
  }
  comp_mat.set_size(c_buffered_signal.size(0), c_buffered_signal.size(1),
                    c_buffered_signal.size(2));
  for (i = 0; i < loop_ub_tmp; i++) {
    comp_mat[i] = c_buffered_signal[i];
  }
  iy = 0;
  for (int j{0}; j < loop_ub_tmp; j++) {
    iy += idx[j];
  }
  iy = loop_ub_tmp - iy;
  k0 = -1;
  for (int j{0}; j < loop_ub_tmp; j++) {
    if ((j + 1 > loop_ub_tmp) || (!idx[j])) {
      k0++;
      comp_mat[k0] = comp_mat[j];
    }
  }
  if ((c_buffered_signal.size(0) != 1) && (c_buffered_signal.size(1) == 1) &&
      (comp_mat.size(2) == 1)) {
    if (iy < 1) {
      iy = 0;
    }
    b_comp_mat.set_size(iy);
    for (i = 0; i < iy; i++) {
      b_comp_mat[i] = comp_mat[i];
    }
    b_buffered_signal.set_size(iy, 1);
    for (i = 0; i < iy; i++) {
      b_buffered_signal[i] = b_comp_mat[i];
    }
  } else {
    if (iy < 1) {
      iy = 0;
    }
    b_buffered_signal.set_size(1, iy);
    for (i = 0; i < iy; i++) {
      b_buffered_signal[b_buffered_signal.size(0) * i] = comp_mat[i];
    }
  }
  buffered_signal.set_size(
      static_cast<int>(static_cast<short>(buff_sig.size(0))),
      static_cast<int>(static_cast<short>(buff_sig.size(1))));
  iy = static_cast<short>(buff_sig.size(0)) *
       static_cast<short>(buff_sig.size(1));
  for (i = 0; i < iy; i++) {
    buffered_signal[i] = b_buffered_signal[i];
  }
}

// End of code generation (sigbuff.cpp)
