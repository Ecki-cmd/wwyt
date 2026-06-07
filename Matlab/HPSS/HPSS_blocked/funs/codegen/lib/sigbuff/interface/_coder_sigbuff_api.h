//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// _coder_sigbuff_api.h
//
// Code generation for function 'sigbuff'
//

#ifndef _CODER_SIGBUFF_API_H
#define _CODER_SIGBUFF_API_H

// Include files
#include "coder_array_mex.h"
#include "emlrt.h"
#include "mex.h"
#include "tmwtypes.h"
#include <algorithm>
#include <cstring>

// Variable Declarations
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

// Function Declarations
void sigbuff(coder::array<real_T, 2U> *b_signal,
             coder::array<real_T, 2U> *buff_sig, real_T dim,
             coder::array<real_T, 2U> *buffered_signal);

void sigbuff_api(const mxArray *const prhs[3], const mxArray **plhs);

void sigbuff_atexit();

void sigbuff_initialize();

void sigbuff_terminate();

void sigbuff_xil_shutdown();

void sigbuff_xil_terminate();

#endif
// End of code generation (_coder_sigbuff_api.h)
