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
#include "blp_webtool_entry_data.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Type Definitions */
#ifndef typedef_cell_wrap_7
#define typedef_cell_wrap_7
typedef struct {
  char f1[4];
} cell_wrap_7;
#endif /* typedef_cell_wrap_7 */

#ifndef typedef_cell_wrap_9
#define typedef_cell_wrap_9
typedef struct {
  char f1[11];
} cell_wrap_9;
#endif /* typedef_cell_wrap_9 */

#ifndef typedef_cell_wrap_23
#define typedef_cell_wrap_23
typedef struct {
  char f1[10];
} cell_wrap_23;
#endif /* typedef_cell_wrap_23 */

#ifndef typedef_cell_wrap_19
#define typedef_cell_wrap_19
typedef struct {
  emxArray_char_T_1x11 f1;
} cell_wrap_19;
#endif /* typedef_cell_wrap_19 */

/* Function Definitions */
void b_strcmp(bool b_bool[2])
{
  static const char b[4] = {'s', 'a', 'm', 'e'};
  static const char b_b[4] = {'n', 'e', 'x', 't'};
  cell_wrap_7 r;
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

void d_strcmp(const char a[11], bool b_bool[2])
{
  cell_wrap_9 r;
  int i;
  for (i = 0; i < 11; i++) {
    r.f1[i] = a[i];
  }
  int ret;
  ret = memcmp(&r.f1[0], &cv[0], 11U);
  b_bool[0] = (ret == 0);
  b_bool[1] = false;
}

void e_strcmp(const char a_data[], const int a_size[2], bool b_bool[2])
{
  static const char b[4] = {'f', 'l', 'a', 't'};
  cell_wrap_19 r;
  int ret;
  ret = a_size[1];
  memcpy(&r.f1.data[0], &a_data[0], (unsigned int)ret * sizeof(char));
  b_bool[0] = false;
  if (a_size[1] == 11) {
    ret = memcmp(&r.f1.data[0], &cv2[0], 11U);
    b_bool[0] = (ret == 0);
  }
  b_bool[1] = false;
  if (a_size[1] == 4) {
    ret = memcmp(&r.f1.data[0], &b[0], 4U);
    b_bool[1] = (ret == 0);
  }
}

bool f_strcmp(const char a_data[], const int a_size[2])
{
  static const char b[4] = {'f', 'l', 'a', 't'};
  bool b_bool;
  b_bool = false;
  if (a_size[1] == 4) {
    int ret;
    ret = memcmp(&a_data[0], &b[0], 4U);
    b_bool = (ret == 0);
  }
  return b_bool;
}

void g_strcmp(const char a[10], bool b_bool[2])
{
  cell_wrap_23 r;
  int i;
  for (i = 0; i < 10; i++) {
    r.f1[i] = a[i];
  }
  int ret;
  ret = memcmp(&r.f1[0], &cv3[0], 10U);
  b_bool[0] = (ret == 0);
  b_bool[1] = false;
}

bool h_strcmp(const char a[10])
{
  int ret;
  ret = memcmp(&a[0], &cv3[0], 10U);
  return ret == 0;
}

void i_strcmp(const char a_data[], bool b_bool[3])
{
  cell_wrap_19 r;
  int i;
  for (i = 0; i < 9; i++) {
    r.f1.data[i] = a_data[i];
  }
  int ret;
  b_bool[0] = false;
  b_bool[1] = false;
  ret = memcmp(&r.f1.data[0], &cv4[0], 9U);
  b_bool[2] = (ret == 0);
}

bool j_strcmp(const char a_data[])
{
  int ret;
  ret = memcmp(&a_data[0], &cv4[0], 9U);
  return ret == 0;
}

bool k_strcmp(const char a_data[])
{
  int ret;
  ret = memcmp(&a_data[0], &cv3[0], 10U);
  return ret == 0;
}

bool l_strcmp(const char a_data[], const int a_size[2])
{
  static const char b[6] = {'g', 'r', 'i', 'd', 'd', 'y'};
  bool b_bool;
  b_bool = false;
  if (a_size[1] == 6) {
    int ret;
    ret = memcmp(&a_data[0], &b[0], 6U);
    b_bool = (ret == 0);
  }
  return b_bool;
}

/* End of code generation (strcmp.c) */
