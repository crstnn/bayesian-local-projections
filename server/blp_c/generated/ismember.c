/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ismember.c
 *
 * Code generation for function 'ismember'
 *
 */

/* Include files */
#include "ismember.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
int isMember(const double a_data[], int a_size, bool tf_data[])
{
  int j;
  int tf_size;
  tf_size = a_size;
  for (j = 0; j < a_size; j++) {
    int k;
    bool exitg1;
    tf_data[j] = false;
    k = 0;
    exitg1 = false;
    while (!exitg1 && (k < 3)) {
      if (a_data[j] == (((double)k + 1.0) - 1.0) - 1.0) {
        tf_data[j] = true;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }
  return tf_size;
}

/* End of code generation (ismember.c) */
