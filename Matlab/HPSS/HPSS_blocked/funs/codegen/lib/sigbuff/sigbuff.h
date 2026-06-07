//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// sigbuff.h
//
// Code generation for function 'sigbuff'
//

#ifndef SIGBUFF_H
#define SIGBUFF_H

// Include files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
extern void sigbuff(const coder::array<double, 2U> &b_signal,
                    const coder::array<double, 2U> &buff_sig, double dim,
                    coder::array<double, 2U> &buffered_signal);

#endif
// End of code generation (sigbuff.h)
