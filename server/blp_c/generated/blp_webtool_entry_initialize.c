/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_webtool_entry_initialize.c
 *
 * Code generation for function 'blp_webtool_entry_initialize'
 *
 */

/* Include files */
#include "blp_webtool_entry_initialize.h"
#include "GEN_BETA.h"
#include "blp_webtool_entry_data.h"
#include "eml_rand_mt19937ar_stateful.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void blp_webtool_entry_initialize(void)
{
  c_eml_rand_mt19937ar_stateful_i();
  GEN_BETA_init();
  isInitialized_blp_webtool_entry = true;
}

/* End of code generation (blp_webtool_entry_initialize.c) */
