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
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "eml_int_forloop_overflow_error.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
bool b_isMember(double a)
{
  bool tf;
  tf = false;
  return (a == 0.0) || tf;
}

void c_isMember(const emxArray_real_T *a, emxArray_boolean_T *tf)
{
  const double *a_data;
  int j;
  int loop_ub;
  int na;
  bool *tf_data;
  a_data = a->data;
  na = a->size[1];
  loop_ub = tf->size[0] * tf->size[1];
  tf->size[0] = 1;
  tf->size[1] = a->size[1];
  emxEnsureCapacity_boolean_T(tf, loop_ub);
  tf_data = tf->data;
  loop_ub = a->size[1];
  for (j = 0; j < loop_ub; j++) {
    tf_data[j] = false;
  }
  if (a->size[1] > 2147483646) {
    eml_int_forloop_overflow_error();
  }
  for (j = 0; j < na; j++) {
    if (a_data[j] == 0.0) {
      tf_data[j] = true;
    }
  }
}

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
