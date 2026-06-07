//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// _coder_medianTime_api.h
//
// Code generation for function 'medianTime'
//

#ifndef _CODER_MEDIANTIME_API_H
#define _CODER_MEDIANTIME_API_H

// Include files
#include "emlrt.h"
#include "mex.h"
#include "tmwtypes.h"
#include <algorithm>
#include <cstring>

// Variable Declarations
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

// Function Declarations
void medianTime(real_T matrix[18432], real_T med[1024]);

void medianTime_api(const mxArray *prhs, const mxArray **plhs);

void medianTime_atexit();

void medianTime_initialize();

void medianTime_terminate();

void medianTime_xil_shutdown();

void medianTime_xil_terminate();

#endif
// End of code generation (_coder_medianTime_api.h)
