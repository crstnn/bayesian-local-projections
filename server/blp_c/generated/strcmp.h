/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * strcmp.h
 *
 * Code generation for function 'strcmp'
 *
 */

#ifndef STRCMP_H
#define STRCMP_H

/* Include files */
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

/* Custom Header Code */
#include "blp_progress.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void b_strcmp(bool b_bool[2]);

bool c_strcmp(const char a[4]);

void d_strcmp(const char a[11], bool b_bool[2]);

void e_strcmp(const char a_data[], const int a_size[2], bool b_bool[2]);

bool f_strcmp(const char a_data[], const int a_size[2]);

void g_strcmp(const char a[10], bool b_bool[2]);

bool h_strcmp(const char a[10]);

void i_strcmp(const char a_data[], bool b_bool[3]);

bool j_strcmp(const char a_data[]);

bool k_strcmp(const char a_data[]);

bool l_strcmp(const char a_data[], const int a_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (strcmp.h) */
