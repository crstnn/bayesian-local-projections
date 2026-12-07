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

void emxFreeStruct_struct_T(b_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->dummies);
  emxFree_real_T(&pStruct->block_exogenous_controls);
}

void emxFreeStruct_struct_T1(d_struct_T *pStruct)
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

void emxFreeStruct_struct_T2(c_struct_T *pStruct)
{
  emxFree_real_T(&pStruct->block_exogenous_controls);
  emxFree_real_T(&pStruct->dummies);
  emxFree_real_T(&pStruct->dummies1);
  emxFree_real_T(&pStruct->dummies2);
}

void emxFreeStruct_struct_T3(f_struct_T *pStruct)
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

void emxInitStruct_struct_T(b_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->dummies, 2);
  pStruct->dummy_equations.size[0] = 0;
  pStruct->dummy_equations.size[1] = 0;
  emxInit_real_T(&pStruct->block_exogenous_controls, 2);
  pStruct->sign_restrictions.size[0] = 0;
}

void emxInitStruct_struct_T1(d_struct_T *pStruct)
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

void emxInitStruct_struct_T2(c_struct_T *pStruct)
{
  emxInit_real_T(&pStruct->block_exogenous_controls, 2);
  emxInit_real_T(&pStruct->dummies, 2);
  pStruct->dummy_equations.size[0] = 0;
  pStruct->dummy_equations.size[1] = 0;
  emxInit_real_T(&pStruct->dummies1, 1);
  emxInit_real_T(&pStruct->dummies2, 1);
  pStruct->sign_restrictions.size[0] = 0;
}

void emxInitStruct_struct_T3(f_struct_T *pStruct)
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

/* End of code generation (blp_webtool_entry_emxutil.c) */
