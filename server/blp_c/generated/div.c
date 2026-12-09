/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * div.c
 *
 * Code generation for function 'div'
 *
 */

/* Include files */
#include "div.h"
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void binary_expand_op_31(d_struct_T *in1, const double in2_data[],
                         const int *in2_size, const double in3_data[],
                         const int *in3_size)
{
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (*in3_size == 1) {
    loop_ub = *in2_size;
  } else {
    loop_ub = *in3_size;
  }
  in1->threshold_prior_density.size[0] = loop_ub;
  stride_0_0 = (*in2_size != 1);
  stride_1_0 = (*in3_size != 1);
  for (i = 0; i < loop_ub; i++) {
    in1->threshold_prior_density.data[i] =
        in2_data[i * stride_0_0] / in3_data[i * stride_1_0];
  }
}

void binary_expand_op_32(d_struct_T *in1, const b_struct_T *in2,
                         const double in3_data[], const int *in3_size)
{
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (*in3_size == 1) {
    loop_ub = in2->threshold_grid_prob.size[0];
  } else {
    loop_ub = *in3_size;
  }
  in1->threshold_post_density.size[0] = loop_ub;
  stride_0_0 = (in2->threshold_grid_prob.size[0] != 1);
  stride_1_0 = (*in3_size != 1);
  for (i = 0; i < loop_ub; i++) {
    in1->threshold_post_density.data[i] =
        in2->threshold_grid_prob.data[i * stride_0_0] /
        in3_data[i * stride_1_0];
  }
}

void binary_expand_op_33(d_struct_T *in1, const double in2_data[],
                         const int *in2_size, const double in3_data[],
                         const int *in3_size)
{
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (*in3_size == 1) {
    loop_ub = *in2_size;
  } else {
    loop_ub = *in3_size;
  }
  in1->threshold_prior_density_p.size[0] = loop_ub;
  stride_0_0 = (*in2_size != 1);
  stride_1_0 = (*in3_size != 1);
  for (i = 0; i < loop_ub; i++) {
    in1->threshold_prior_density_p.data[i] =
        in2_data[i * stride_0_0] / in3_data[i * stride_1_0];
  }
}

void binary_expand_op_34(d_struct_T *in1, const b_struct_T *in2,
                         const double in3_data[], const int *in3_size)
{
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  if (*in3_size == 1) {
    loop_ub = in2->threshold_grid_prob.size[0];
  } else {
    loop_ub = *in3_size;
  }
  in1->threshold_post_density_p.size[0] = loop_ub;
  stride_0_0 = (in2->threshold_grid_prob.size[0] != 1);
  stride_1_0 = (*in3_size != 1);
  for (i = 0; i < loop_ub; i++) {
    in1->threshold_post_density_p.data[i] =
        in2->threshold_grid_prob.data[i * stride_0_0] /
        in3_data[i * stride_1_0];
  }
}

void rdivide(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  b_in1->size[1] = 1;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] / in2_data[i * stride_1_0];
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = 1;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }
  emxFree_real_T(&b_in1);
}

/* End of code generation (div.c) */
