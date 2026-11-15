/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * strcmp.c
 *
 * Code generation for function 'strcmp'
 *
 */

/* Include files */
#include "strcmp.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Type Definitions */
#ifndef typedef_cell_wrap_6
#define typedef_cell_wrap_6
typedef struct {
  char f1[4];
} cell_wrap_6;
#endif /* typedef_cell_wrap_6 */

/* Function Definitions */
void b_strcmp(bool b_bool[2])
{
  static const char b[4] = {'s', 'a', 'm', 'e'};
  static const char b_b[4] = {'n', 'e', 'x', 't'};
  cell_wrap_6 r;
  int ret;
  r.f1[0] = 's';
  r.f1[1] = 'a';
  r.f1[2] = 'm';
  r.f1[3] = 'e';
  ret = memcmp(&r.f1[0], &b[0], 4U);
  b_bool[0] = (ret == 0);
  ret = memcmp(&r.f1[0], &b_b[0], 4U);
  b_bool[1] = (ret == 0);
}

bool c_strcmp(const char a[4])
{
  static const char b[4] = {'s', 'a', 'm', 'e'};
  int ret;
  ret = memcmp(&a[0], &b[0], 4U);
  return ret == 0;
}

/* End of code generation (strcmp.c) */
