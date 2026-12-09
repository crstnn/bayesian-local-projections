/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * blp_webtool_entry_emxutil.c
 *
 * Code generation for function 'blp_webtool_entry_emxutil'
 *
 */

/* Include files */
#include "blp_webtool_entry_emxutil.h"
#include "blp_webtool_entry_types.h"
#include "rt_nonfinite.h"
#include "lapacke.h"
#include <stdlib.h>
#include <string.h>

/* Function Definitions */
void emxEnsureCapacity_boolean_T(emxArray_boolean_T *emxArray, int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = malloc((unsigned int)newCapacity * sizeof(bool));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(bool) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (bool *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
}

void emxEnsureCapacity_cell_wrap_0(emxArray_cell_wrap_0 *emxArray, int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = calloc((unsigned int)newCapacity, sizeof(cell_wrap_0));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data,
             sizeof(cell_wrap_0) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (cell_wrap_0 *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
  if (oldNumel > newNumel) {
    emxTrim_cell_wrap_0(emxArray, newNumel, oldNumel);
  } else if (oldNumel < newNumel) {
    emxExpand_cell_wrap_0(emxArray, oldNumel, newNumel);
  }
}

void emxEnsureCapacity_cell_wrap_21(emxArray_cell_wrap_21 *emxArray,
                                    int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = calloc((unsigned int)newCapacity, sizeof(cell_wrap_21));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data,
             sizeof(cell_wrap_21) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (cell_wrap_21 *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
  if (oldNumel > newNumel) {
    emxTrim_cell_wrap_21(emxArray, newNumel, oldNumel);
  } else if (oldNumel < newNumel) {
    emxExpand_cell_wrap_21(emxArray, oldNumel, newNumel);
  }
}

void emxEnsureCapacity_int16_T(emxArray_int16_T *emxArray, int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = malloc((unsigned int)newCapacity * sizeof(short));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(short) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (short *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
}

void emxEnsureCapacity_int32_T(emxArray_int32_T *emxArray, int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = malloc((unsigned int)newCapacity * sizeof(int));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(int) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (int *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
}

void emxEnsureCapacity_lapack_int(emxArray_lapack_int *emxArray, int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = malloc((unsigned int)newCapacity * sizeof(lapack_int));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data,
             sizeof(lapack_int) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (lapack_int *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
}

void emxEnsureCapacity_real_T(emxArray_real_T *emxArray, int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = malloc((unsigned int)newCapacity * sizeof(double));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(double) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (double *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
}

void emxEnsureCapacity_uint32_T(emxArray_uint32_T *emxArray, int oldNumel)
{
  int i;
  int newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    int newCapacity;
    newCapacity = emxArray->allocatedSize;
    if (newCapacity < 16) {
      newCapacity = 16;
    }
    while (newCapacity < newNumel) {
      if (newCapacity > 1073741823) {
        newCapacity = MAX_int32_T;
      } else {
        newCapacity *= 2;
      }
    }
    newData = malloc((unsigned int)newCapacity * sizeof(unsigned int));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data,
             sizeof(unsigned int) * (unsigned int)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (unsigned int *)newData;
    emxArray->allocatedSize = newCapacity;
    emxArray->canFreeData = true;
  }
}

void emxExpand_cell_wrap_0(emxArray_cell_wrap_0 *emxArray, int fromIndex,
                           int toIndex)
{
  int i;
  for (i = fromIndex; i < toIndex; i++) {
    emxInitStruct_cell_wrap_0(&emxArray->data[i]);
  }
}

void emxExpand_cell_wrap_21(emxArray_cell_wrap_21 *emxArray, int fromIndex,
                            int toIndex)
{
  int i;
  for (i = fromIndex; i < toIndex; i++) {
    emxInitStruct_cell_wrap_21(&emxArray->data[i]);
  }
}

void emxFreeStruct_cell_wrap_0(cell_wrap_0 *pStruct)
{
  emxFree_real_T(&pStruct->f1);
}

void emxFreeStruct_cell_wrap_21(cell_wrap_21 *pStruct)
{
  emxFree_real_T(&pStruct->f1);
}

void emxFreeStruct_cell_wrap_33(cell_wrap_33 *pStruct)
{
  emxFree_real_T(&pStruct->f1);
}

void emxFreeStruct_struct_T(e_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->dummies);
  emxFree_real_T(&pStruct->block_exogenous_controls);
}

void emxFreeStruct_struct_T1(g_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->irfs);
  emxFree_real_T(&pStruct->ses);
  emxFree_real_T(&pStruct->irfs_lower);
  emxFree_real_T(&pStruct->irfs_upper);
  emxFree_real_T(&pStruct->Bayes_irfs);
  emxFree_real_T(&pStruct->Bayes_ses);
  emxFree_real_T(&pStruct->Bayes_irfs_median);
  emxFree_real_T(&pStruct->Bayes_irfs_lower);
  emxFree_real_T(&pStruct->Bayes_irfs_upper);
  emxFree_real_T(&pStruct->posterior_moments);
  emxFree_real_T(&pStruct->sc_pe);
  emxFree_real_T(&pStruct->sc_sd);
  emxFree_real_T(&pStruct->sc_lower);
  emxFree_real_T(&pStruct->sc_upper);
  emxFree_real_T(&pStruct->sc2_pe);
  emxFree_real_T(&pStruct->sc2_lower);
  emxFree_real_T(&pStruct->sc2_upper);
  emxFree_real_T(&pStruct->sc5_pe);
  emxFree_real_T(&pStruct->sc5_sd);
  emxFree_real_T(&pStruct->sc5_lower);
  emxFree_real_T(&pStruct->sc5_upper);
  emxFree_real_T(&pStruct->Bayes_irfs_compare);
  emxFree_real_T(&pStruct->Bayes_ses_compare);
  emxFree_real_T(&pStruct->Bayes_irfs_lower_compare);
  emxFree_real_T(&pStruct->Bayes_irfs_upper_compare);
  emxFree_real_T(&pStruct->irfmm);
  emxFree_real_T(&pStruct->irfdiffmm);
  emxFreeStruct_struct_T2(&pStruct->opts);
}

void emxFreeStruct_struct_T2(f_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->block_exogenous_controls);
  emxFree_real_T(&pStruct->dummies);
  emxFree_real_T(&pStruct->dummies1);
  emxFree_real_T(&pStruct->dummies2);
}

void emxFreeStruct_struct_T3(i_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->block_exogenous_controls);
  emxFree_real_T(&pStruct->dummies);
  emxFree_real_T(&pStruct->dummies1);
  emxFree_real_T(&pStruct->dummies2);
}

void emxFreeStruct_struct_T4(struct_T *pStruct)
{
  emxFree_real_T(&pStruct->irfmm);
  emxFree_real_T(&pStruct->irfdiffmm);
  emxFree_real_T(&pStruct->Bayes_irfs);
  emxFree_real_T(&pStruct->Bayes_irfs_median);
  emxFree_real_T(&pStruct->Bayes_irfs_lower);
  emxFree_real_T(&pStruct->Bayes_irfs_upper);
  emxFree_real_T(&pStruct->corrmm);
  emxFree_real_T(&pStruct->corr5mm);
  emxFree_real_T(&pStruct->corr2mm);
  emxFree_real_T(&pStruct->corrhmm);
  emxFree_real_T(&pStruct->thetamm);
}

void emxFreeStruct_struct_T5(j_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->dummies);
  emxFree_real_T(&pStruct->block_exogenous_controls);
}

void emxFreeStruct_struct_T6(d_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->irfs);
  emxFree_real_T(&pStruct->ses);
  emxFree_real_T(&pStruct->irfs_lower);
  emxFree_real_T(&pStruct->irfs_upper);
  emxFree_real_T(&pStruct->irfs_bayes_threshold);
  emxFree_real_T(&pStruct->irfs_bayes_threshold_lower);
  emxFree_real_T(&pStruct->irfs_bayes_threshold_upper);
  emxFree_real_T(&pStruct->Bayes_irfs);
  emxFree_real_T(&pStruct->Bayes_ses);
  emxFree_real_T(&pStruct->Bayes_irfs_lower);
  emxFree_real_T(&pStruct->Bayes_irfs_upper);
  emxFree_real_T(&pStruct->posterior_moments);
  emxFree_real_T(&pStruct->irfmm);
  emxFree_real_T(&pStruct->irfdiffmm);
  emxFree_real_T(&pStruct->thresholdmm);
  emxFree_real_T(&pStruct->thresholdmm_all);
  emxFree_real_T(&pStruct->irfs_diff_regimes);
  emxFree_real_T(&pStruct->irfs_diff_regimes_ses);
  emxFree_real_T(&pStruct->irfs_diff_regimes_lower);
  emxFree_real_T(&pStruct->irfs_diff_regimes_upper);
  emxFree_real_T(&pStruct->regime_weights);
  emxFree_real_T(&pStruct->regime_weights_bayes);
  emxFree_real_T(&pStruct->regime_indicator);
  emxFree_real_T(&pStruct->counterfact_mean);
  emxFree_real_T(&pStruct->counterfact_lower);
  emxFree_real_T(&pStruct->counterfact_upper);
  emxFree_real_T(&pStruct->corrmm);
  emxFree_real_T(&pStruct->corr2mm);
  emxFree_real_T(&pStruct->corr5mm);
  emxFree_real_T(&pStruct->corrhmm);
  emxFree_real_T(&pStruct->endogenous_variables);
  emxFree_real_T(&pStruct->shock_series);
  emxFreeStruct_struct_T7(&pStruct->opts);
}

void emxFreeStruct_struct_T7(c_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->block_exogenous_controls);
  emxFree_real_T(&pStruct->dummies);
  emxFree_real_T(&pStruct->dummies1);
  emxFree_real_T(&pStruct->dummies2);
}

void emxFreeStruct_struct_T8(k_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->block_exogenous_controls);
  emxFree_real_T(&pStruct->dummies);
  emxFree_real_T(&pStruct->dummies1);
  emxFree_real_T(&pStruct->dummies2);
}

void emxFreeStruct_struct_T9(b_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->irfmm);
  emxFree_real_T(&pStruct->irfdiffmm);
  emxFree_real_T(&pStruct->corrmm);
  emxFree_real_T(&pStruct->corr5mm);
  emxFree_real_T(&pStruct->corr2mm);
  emxFree_real_T(&pStruct->corrhmm);
  emxFree_real_T(&pStruct->thresholdmm);
  emxFree_real_T(&pStruct->thresholdmm_all);
  emxFree_real_T(&pStruct->Bayes_irfs);
  emxFree_real_T(&pStruct->Bayes_irfs_median);
  emxFree_real_T(&pStruct->Bayes_irfs_lower);
  emxFree_real_T(&pStruct->Bayes_irfs_upper);
}

void emxFree_boolean_T(emxArray_boolean_T **pEmxArray)
{
  if (*pEmxArray != (emxArray_boolean_T *)NULL) {
    if (((*pEmxArray)->data != (bool *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_boolean_T *)NULL;
  }
}

void emxFree_cell_wrap_0(emxArray_cell_wrap_0 **pEmxArray)
{
  int i;
  if (*pEmxArray != (emxArray_cell_wrap_0 *)NULL) {
    if ((*pEmxArray)->data != (cell_wrap_0 *)NULL) {
      int numEl;
      numEl = 1;
      for (i = 0; i < (*pEmxArray)->numDimensions; i++) {
        numEl *= (*pEmxArray)->size[i];
      }
      for (i = 0; i < numEl; i++) {
        emxFreeStruct_cell_wrap_0(&(*pEmxArray)->data[i]);
      }
      if ((*pEmxArray)->canFreeData) {
        free((*pEmxArray)->data);
      }
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_cell_wrap_0 *)NULL;
  }
}

void emxFree_cell_wrap_21(emxArray_cell_wrap_21 **pEmxArray)
{
  int i;
  if (*pEmxArray != (emxArray_cell_wrap_21 *)NULL) {
    if ((*pEmxArray)->data != (cell_wrap_21 *)NULL) {
      int numEl;
      numEl = 1;
      for (i = 0; i < (*pEmxArray)->numDimensions; i++) {
        numEl *= (*pEmxArray)->size[i];
      }
      for (i = 0; i < numEl; i++) {
        emxFreeStruct_cell_wrap_21(&(*pEmxArray)->data[i]);
      }
      if ((*pEmxArray)->canFreeData) {
        free((*pEmxArray)->data);
      }
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_cell_wrap_21 *)NULL;
  }
}

void emxFree_int16_T(emxArray_int16_T **pEmxArray)
{
  if (*pEmxArray != (emxArray_int16_T *)NULL) {
    if (((*pEmxArray)->data != (short *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_int16_T *)NULL;
  }
}

void emxFree_int32_T(emxArray_int32_T **pEmxArray)
{
  if (*pEmxArray != (emxArray_int32_T *)NULL) {
    if (((*pEmxArray)->data != (int *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_int32_T *)NULL;
  }
}

void emxFree_lapack_int(emxArray_lapack_int **pEmxArray)
{
  if (*pEmxArray != (emxArray_lapack_int *)NULL) {
    if (((*pEmxArray)->data != (lapack_int *)NULL) &&
        (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_lapack_int *)NULL;
  }
}

void emxFree_real_T(emxArray_real_T **pEmxArray)
{
  if (*pEmxArray != (emxArray_real_T *)NULL) {
    if (((*pEmxArray)->data != (double *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_real_T *)NULL;
  }
}

void emxFree_uint32_T(emxArray_uint32_T **pEmxArray)
{
  if (*pEmxArray != (emxArray_uint32_T *)NULL) {
    if (((*pEmxArray)->data != (unsigned int *)NULL) &&
        (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }
    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_uint32_T *)NULL;
  }
}

void emxInitStruct_cell_wrap_0(cell_wrap_0 *pStruct)
{
  emxInit_real_T(&pStruct->f1, 2);
}

void emxInitStruct_cell_wrap_21(cell_wrap_21 *pStruct)
{
  emxInit_real_T(&pStruct->f1, 1);
}

void emxInitStruct_cell_wrap_33(cell_wrap_33 *pStruct)
{
  emxInit_real_T(&pStruct->f1, 3);
}

void emxInitStruct_struct_T(e_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->dummies, 2);
  pStruct->dummy_equations.size[0] = 0;
  pStruct->dummy_equations.size[1] = 0;
  emxInit_real_T(&pStruct->block_exogenous_controls, 2);
  pStruct->sign_restrictions.size[0] = 0;
}

void emxInitStruct_struct_T1(g_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->irfs, 2);
  emxInit_real_T(&pStruct->ses, 2);
  emxInit_real_T(&pStruct->irfs_lower, 2);
  emxInit_real_T(&pStruct->irfs_upper, 2);
  emxInit_real_T(&pStruct->Bayes_irfs, 2);
  emxInit_real_T(&pStruct->Bayes_ses, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_median, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_lower, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_upper, 2);
  emxInit_real_T(&pStruct->posterior_moments, 2);
  emxInit_real_T(&pStruct->sc_pe, 2);
  emxInit_real_T(&pStruct->sc_sd, 2);
  emxInit_real_T(&pStruct->sc_lower, 2);
  emxInit_real_T(&pStruct->sc_upper, 2);
  emxInit_real_T(&pStruct->sc2_pe, 2);
  emxInit_real_T(&pStruct->sc2_lower, 2);
  emxInit_real_T(&pStruct->sc2_upper, 2);
  emxInit_real_T(&pStruct->sc5_pe, 2);
  emxInit_real_T(&pStruct->sc5_sd, 2);
  emxInit_real_T(&pStruct->sc5_lower, 2);
  emxInit_real_T(&pStruct->sc5_upper, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_compare, 2);
  emxInit_real_T(&pStruct->Bayes_ses_compare, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_lower_compare, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_upper_compare, 2);
  emxInit_real_T(&pStruct->irfmm, 2);
  emxInit_real_T(&pStruct->irfdiffmm, 2);
  pStruct->norm_sign.size[0] = 0;
  emxInitStruct_struct_T2(&pStruct->opts);
}

void emxInitStruct_struct_T2(f_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->block_exogenous_controls, 2);
  emxInit_real_T(&pStruct->dummies, 2);
  pStruct->dummy_equations.size[0] = 0;
  pStruct->dummy_equations.size[1] = 0;
  emxInit_real_T(&pStruct->dummies1, 1);
  emxInit_real_T(&pStruct->dummies2, 1);
  pStruct->sign_restrictions.size[0] = 0;
}

void emxInitStruct_struct_T3(i_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->block_exogenous_controls, 2);
  emxInit_real_T(&pStruct->dummies, 2);
  pStruct->dummy_equations.size[0] = 0;
  pStruct->dummy_equations.size[1] = 0;
  emxInit_real_T(&pStruct->dummies1, 1);
  emxInit_real_T(&pStruct->dummies2, 1);
  pStruct->sign_restrictions.size[0] = 0;
  pStruct->norm_sign.size[0] = 0;
}

void emxInitStruct_struct_T4(struct_T *pStruct)
{
  emxInit_real_T(&pStruct->irfmm, 2);
  emxInit_real_T(&pStruct->irfdiffmm, 2);
  emxInit_real_T(&pStruct->Bayes_irfs, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_median, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_lower, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_upper, 2);
  emxInit_real_T(&pStruct->corrmm, 2);
  emxInit_real_T(&pStruct->corr5mm, 2);
  emxInit_real_T(&pStruct->corr2mm, 2);
  emxInit_real_T(&pStruct->corrhmm, 2);
  emxInit_real_T(&pStruct->thetamm, 2);
}

void emxInitStruct_struct_T5(j_struct_T *pStruct)
{
  pStruct->threshold_level.size[0] = 0;
  pStruct->threshold_level.size[1] = 0;
  pStruct->threshold_level_pct.size[0] = 0;
  pStruct->threshold_level_pct.size[1] = 0;
  pStruct->threshold_prior.size[0] = 0;
  pStruct->threshold_prior.size[1] = 0;
  pStruct->threshold_prior_center_value.size[0] = 0;
  pStruct->threshold_prior_center_value.size[1] = 0;
  pStruct->threshold_prior_center_pct.size[0] = 0;
  pStruct->threshold_prior_center_pct.size[1] = 0;
  emxInit_real_T(&pStruct->dummies, 2);
  pStruct->dummy_equations.size[0] = 0;
  pStruct->dummy_equations.size[1] = 0;
  emxInit_real_T(&pStruct->block_exogenous_controls, 2);
  pStruct->sign_restrictions.size[0] = 0;
}

void emxInitStruct_struct_T6(d_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->irfs, 2);
  emxInit_real_T(&pStruct->ses, 2);
  emxInit_real_T(&pStruct->irfs_lower, 2);
  emxInit_real_T(&pStruct->irfs_upper, 2);
  emxInit_real_T(&pStruct->irfs_bayes_threshold, 2);
  emxInit_real_T(&pStruct->irfs_bayes_threshold_lower, 2);
  emxInit_real_T(&pStruct->irfs_bayes_threshold_upper, 2);
  emxInit_real_T(&pStruct->Bayes_irfs, 2);
  emxInit_real_T(&pStruct->Bayes_ses, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_lower, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_upper, 2);
  emxInit_real_T(&pStruct->posterior_moments, 2);
  emxInit_real_T(&pStruct->irfmm, 2);
  emxInit_real_T(&pStruct->irfdiffmm, 2);
  emxInit_real_T(&pStruct->thresholdmm, 2);
  emxInit_real_T(&pStruct->thresholdmm_all, 2);
  pStruct->threshold_prior.size[0] = 0;
  pStruct->threshold_prior.size[1] = 0;
  pStruct->threshold_prior_center.size[0] = 0;
  pStruct->threshold_prior_center.size[1] = 0;
  pStruct->threshold_grid.size[0] = 0;
  pStruct->threshold_grid_prctile.size[0] = 0;
  pStruct->threshold_grid_p.size[0] = 0;
  pStruct->threshold_post_density_p.size[0] = 0;
  pStruct->threshold_prior_density_p.size[0] = 0;
  pStruct->threshold_prior_p.size[0] = 0;
  pStruct->threshold_prior_p_density.size[0] = 0;
  pStruct->threshold_post_density.size[0] = 0;
  pStruct->threshold_prior_density.size[0] = 0;
  emxInit_real_T(&pStruct->irfs_diff_regimes, 2);
  emxInit_real_T(&pStruct->irfs_diff_regimes_ses, 2);
  emxInit_real_T(&pStruct->irfs_diff_regimes_lower, 2);
  emxInit_real_T(&pStruct->irfs_diff_regimes_upper, 2);
  emxInit_real_T(&pStruct->regime_weights, 1);
  emxInit_real_T(&pStruct->regime_weights_bayes, 1);
  pStruct->threshold_grid_prob.size[0] = 0;
  pStruct->threshold_grid_prob.size[1] = 0;
  emxInit_real_T(&pStruct->regime_indicator, 1);
  emxInit_real_T(&pStruct->counterfact_mean, 2);
  emxInit_real_T(&pStruct->counterfact_lower, 2);
  emxInit_real_T(&pStruct->counterfact_upper, 2);
  emxInit_real_T(&pStruct->corrmm, 2);
  emxInit_real_T(&pStruct->corr2mm, 2);
  emxInit_real_T(&pStruct->corr5mm, 2);
  emxInit_real_T(&pStruct->corrhmm, 2);
  emxInit_real_T(&pStruct->endogenous_variables, 2);
  emxInit_real_T(&pStruct->shock_series, 2);
  pStruct->norm_sign.size[0] = 0;
  emxInitStruct_struct_T7(&pStruct->opts);
}

void emxInitStruct_struct_T7(c_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->block_exogenous_controls, 2);
  emxInit_real_T(&pStruct->dummies, 2);
  pStruct->dummy_equations.size[0] = 0;
  pStruct->dummy_equations.size[1] = 0;
  emxInit_real_T(&pStruct->dummies1, 1);
  emxInit_real_T(&pStruct->dummies2, 1);
  pStruct->sign_restrictions.size[0] = 0;
  pStruct->threshold_level.size[0] = 0;
  pStruct->threshold_level.size[1] = 0;
  pStruct->threshold_level_pct.size[0] = 0;
  pStruct->threshold_level_pct.size[1] = 0;
  pStruct->threshold_prior.size[0] = 0;
  pStruct->threshold_prior.size[1] = 0;
  pStruct->threshold_prior_center_pct.size[0] = 0;
  pStruct->threshold_prior_center_pct.size[1] = 0;
  pStruct->threshold_prior_center_value.size[0] = 0;
  pStruct->threshold_prior_center_value.size[1] = 0;
  pStruct->threshold_lower.size[0] = 0;
  pStruct->threshold_lower.size[1] = 0;
  pStruct->threshold_upper.size[0] = 0;
  pStruct->threshold_upper.size[1] = 0;
  pStruct->norm_sign.size[0] = 0;
}

void emxInitStruct_struct_T8(k_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->block_exogenous_controls, 2);
  emxInit_real_T(&pStruct->dummies, 2);
  pStruct->dummy_equations.size[0] = 0;
  pStruct->dummy_equations.size[1] = 0;
  emxInit_real_T(&pStruct->dummies1, 1);
  emxInit_real_T(&pStruct->dummies2, 1);
  pStruct->sign_restrictions.size[0] = 0;
  pStruct->threshold_level.size[0] = 0;
  pStruct->threshold_level.size[1] = 0;
  pStruct->threshold_level_pct.size[0] = 0;
  pStruct->threshold_level_pct.size[1] = 0;
  pStruct->threshold_prior.size[0] = 0;
  pStruct->threshold_prior.size[1] = 0;
  pStruct->threshold_prior_center_pct.size[0] = 0;
  pStruct->threshold_prior_center_pct.size[1] = 0;
  pStruct->threshold_prior_center_value.size[0] = 0;
  pStruct->threshold_prior_center_value.size[1] = 0;
  pStruct->threshold_lower.size[0] = 0;
  pStruct->threshold_lower.size[1] = 0;
  pStruct->threshold_upper.size[0] = 0;
  pStruct->threshold_upper.size[1] = 0;
}

void emxInitStruct_struct_T9(b_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->irfmm, 2);
  emxInit_real_T(&pStruct->irfdiffmm, 2);
  emxInit_real_T(&pStruct->corrmm, 2);
  emxInit_real_T(&pStruct->corr5mm, 2);
  emxInit_real_T(&pStruct->corr2mm, 2);
  emxInit_real_T(&pStruct->corrhmm, 2);
  emxInit_real_T(&pStruct->thresholdmm, 2);
  emxInit_real_T(&pStruct->thresholdmm_all, 2);
  pStruct->threshold_grid.size[0] = 0;
  pStruct->threshold_grid_prob.size[0] = 0;
  pStruct->threshold_grid_width.size[0] = 0;
  pStruct->threshold_grid_p.size[0] = 0;
  emxInit_real_T(&pStruct->Bayes_irfs, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_median, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_lower, 2);
  emxInit_real_T(&pStruct->Bayes_irfs_upper, 2);
}

void emxInit_boolean_T(emxArray_boolean_T **pEmxArray, int numDimensions)
{
  emxArray_boolean_T *emxArray;
  int i;
  *pEmxArray = (emxArray_boolean_T *)malloc(sizeof(emxArray_boolean_T));
  emxArray = *pEmxArray;
  emxArray->data = (bool *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int *)malloc(sizeof(int) * (unsigned int)numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void emxInit_cell_wrap_0(emxArray_cell_wrap_0 **pEmxArray)
{
  emxArray_cell_wrap_0 *emxArray;
  int i;
  *pEmxArray = (emxArray_cell_wrap_0 *)malloc(sizeof(emxArray_cell_wrap_0));
  emxArray = *pEmxArray;
  emxArray->data = (cell_wrap_0 *)NULL;
  emxArray->numDimensions = 2;
  emxArray->size = (int *)malloc(sizeof(int) * 2U);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < 2; i++) {
    emxArray->size[i] = 0;
  }
}

void emxInit_cell_wrap_21(emxArray_cell_wrap_21 **pEmxArray)
{
  emxArray_cell_wrap_21 *emxArray;
  int i;
  *pEmxArray = (emxArray_cell_wrap_21 *)malloc(sizeof(emxArray_cell_wrap_21));
  emxArray = *pEmxArray;
  emxArray->data = (cell_wrap_21 *)NULL;
  emxArray->numDimensions = 2;
  emxArray->size = (int *)malloc(sizeof(int) * 2U);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < 2; i++) {
    emxArray->size[i] = 0;
  }
}

void emxInit_int16_T(emxArray_int16_T **pEmxArray)
{
  emxArray_int16_T *emxArray;
  *pEmxArray = (emxArray_int16_T *)malloc(sizeof(emxArray_int16_T));
  emxArray = *pEmxArray;
  emxArray->data = (short *)NULL;
  emxArray->numDimensions = 1;
  emxArray->size = (int *)malloc(sizeof(int));
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  emxArray->size[0] = 0;
}

void emxInit_int32_T(emxArray_int32_T **pEmxArray, int numDimensions)
{
  emxArray_int32_T *emxArray;
  int i;
  *pEmxArray = (emxArray_int32_T *)malloc(sizeof(emxArray_int32_T));
  emxArray = *pEmxArray;
  emxArray->data = (int *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int *)malloc(sizeof(int) * (unsigned int)numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void emxInit_lapack_int(emxArray_lapack_int **pEmxArray)
{
  emxArray_lapack_int *emxArray;
  *pEmxArray = (emxArray_lapack_int *)malloc(sizeof(emxArray_lapack_int));
  emxArray = *pEmxArray;
  emxArray->data = (lapack_int *)NULL;
  emxArray->numDimensions = 1;
  emxArray->size = (int *)malloc(sizeof(int));
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  emxArray->size[0] = 0;
}

void emxInit_real_T(emxArray_real_T **pEmxArray, int numDimensions)
{
  emxArray_real_T *emxArray;
  int i;
  *pEmxArray = (emxArray_real_T *)malloc(sizeof(emxArray_real_T));
  emxArray = *pEmxArray;
  emxArray->data = (double *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int *)malloc(sizeof(int) * (unsigned int)numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void emxInit_uint32_T(emxArray_uint32_T **pEmxArray)
{
  emxArray_uint32_T *emxArray;
  int i;
  *pEmxArray = (emxArray_uint32_T *)malloc(sizeof(emxArray_uint32_T));
  emxArray = *pEmxArray;
  emxArray->data = (unsigned int *)NULL;
  emxArray->numDimensions = 2;
  emxArray->size = (int *)malloc(sizeof(int) * 2U);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < 2; i++) {
    emxArray->size[i] = 0;
  }
}

void emxReserve_real_T(emxArray_real_T *emxArray)
{
  int i;
  void *newData;
  if (emxArray->allocatedSize < 2000) {
    int numel;
    numel = 1;
    for (i = 0; i < emxArray->numDimensions; i++) {
      numel *= emxArray->size[i];
    }
    newData = malloc(2000U * sizeof(double));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(double) * (unsigned int)numel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }
    emxArray->data = (double *)newData;
    emxArray->allocatedSize = 2000;
    emxArray->canFreeData = true;
  }
}

void emxTrim_cell_wrap_0(emxArray_cell_wrap_0 *emxArray, int fromIndex,
                         int toIndex)
{
  int i;
  for (i = fromIndex; i < toIndex; i++) {
    emxFreeStruct_cell_wrap_0(&emxArray->data[i]);
  }
}

void emxTrim_cell_wrap_21(emxArray_cell_wrap_21 *emxArray, int fromIndex,
                          int toIndex)
{
  int i;
  for (i = fromIndex; i < toIndex; i++) {
    emxFreeStruct_cell_wrap_21(&emxArray->data[i]);
  }
}

/* End of code generation (blp_webtool_entry_emxutil.c) */
