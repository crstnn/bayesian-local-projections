/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xtrsm.c
 *
 * Code generation for function 'xtrsm'
 *
 */

/* Include files */
#include "xtrsm.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void xtrsm(int m, int n, const emxArray_real_T *A, int lda, emxArray_real_T *B,
           int ldb)
{
  const double *A_data;
  double *B_data;
  int b_i;
  int j;
  int k;
  B_data = B->data;
  A_data = A->data;
  if ((B->size[0] != 0) && (B->size[1] != 0)) {
    for (j = 0; j < n; j++) {
      int jBcol;
      jBcol = ldb * j - 1;
      for (k = m; k >= 1; k--) {
        double d;
        int i;
        int kAcol;
        kAcol = lda * (k - 1) - 1;
        i = k + jBcol;
        d = B_data[i];
        if (d != 0.0) {
          B_data[i] = d / A_data[k + kAcol];
          for (b_i = 0; b_i <= k - 2; b_i++) {
            int i1;
            i1 = (b_i + jBcol) + 1;
            B_data[i1] -= B_data[i] * A_data[(b_i + kAcol) + 1];
          }
        }
      }
    }
  }
}

/* End of code generation (xtrsm.c) */
