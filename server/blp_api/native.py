"""ctypes binding for the MATLAB Coder generated library (server/blp_c).

C signature (server/blp_c/generated/blp_webtool_entry.h):

    void blp_webtool_entry(const emxArray_real_T *endog, const emxArray_real_T *shock,
                           const emxArray_real_T *bx, const double sign_restr_data[],
                           const int sign_restr_size[1], const double settings[20],
                           const emxArray_real_T *dummies, const double dummy_eq_data[],
                           const int dummy_eq_size[2], emxArray_real_T *R, double S[10]);

Arrays are column-major (MATLAB order). The generated emxAPI functions create
and free emxArrays so ownership stays with the library's own allocator.

The generated code keeps global state (random number generator, persistent
variables), so call run() at most once per process; the runner starts a fresh
process for each run, which also makes every run reproducible from the seed.
"""

from __future__ import annotations

import ctypes
import os
import sys
from pathlib import Path
from typing import Callable

import numpy as np

N_SETTINGS = 20
N_SUMMARY = 10
MAX_SIGN = 5
MAX_DUMMIES = 12

ProgressCallback = Callable[[int, int], None]


class EmxArrayReal(ctypes.Structure):
    _fields_ = [
        ("data", ctypes.POINTER(ctypes.c_double)),
        ("size", ctypes.POINTER(ctypes.c_int)),
        ("allocatedSize", ctypes.c_int),
        ("numDimensions", ctypes.c_int),
        ("canFreeData", ctypes.c_bool),
    ]


EmxPtr = ctypes.POINTER(EmxArrayReal)
CProgress = ctypes.CFUNCTYPE(None, ctypes.c_int, ctypes.c_int)


def default_library_path() -> Path:
    env = os.environ.get("BLP_LIB_PATH")
    if env:
        return Path(env)
    build = Path(__file__).resolve().parents[1] / "blp_c" / "build"
    return build / ("blp.dll" if sys.platform == "win32" else "libblp.so")


class BLPLibrary:
    def __init__(self, path: Path | None = None):
        self.path = Path(path or default_library_path())
        if not self.path.exists():
            raise FileNotFoundError(f"BLP library not found at {self.path}; run server/blp_c/build_lib.py")
        # One run has one core, and OpenBLAS reads this once, when it loads.
        os.environ.setdefault("OPENBLAS_NUM_THREADS", "1")
        lib = ctypes.CDLL(str(self.path))

        lib.blp_webtool_entry_initialize.restype = None
        lib.blp_webtool_entry_terminate.restype = None
        lib.emxCreateWrapper_real_T.argtypes = [ctypes.POINTER(ctypes.c_double), ctypes.c_int, ctypes.c_int]
        lib.emxCreateWrapper_real_T.restype = EmxPtr
        lib.emxInitArray_real_T.argtypes = [ctypes.POINTER(EmxPtr), ctypes.c_int]
        lib.emxInitArray_real_T.restype = None
        lib.emxDestroyArray_real_T.argtypes = [EmxPtr]
        lib.emxDestroyArray_real_T.restype = None
        lib.blp_set_progress_callback.argtypes = [CProgress]
        lib.blp_set_progress_callback.restype = None
        lib.blp_webtool_entry.argtypes = [
            EmxPtr, EmxPtr, EmxPtr,
            ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int),
            ctypes.POINTER(ctypes.c_double),
            EmxPtr, ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int),
            EmxPtr, ctypes.POINTER(ctypes.c_double),
        ]
        lib.blp_webtool_entry.restype = None
        self.lib = lib
        self._initialized = False

    def run(self, endog: np.ndarray, shock: np.ndarray, bx: np.ndarray, sign_restr: np.ndarray,
            settings: list[float], dummies: np.ndarray | None = None, dummy_eq: np.ndarray | None = None,
            progress: ProgressCallback | None = None) -> tuple[np.ndarray, np.ndarray]:
        """Run blp_webtool_entry and return (R, S) as NumPy arrays. `dummies` (T x d) has one column per
        outlier date and `dummy_eq` (N x d) is 1 where a dummy enters a response's equation."""
        lib = self.lib
        if not self._initialized:
            lib.blp_webtool_entry_initialize()
            self._initialized = True

        endog = _fortran(endog, 2)
        shock = _fortran(shock.reshape(-1, 1), 2)
        bx = _fortran(bx if bx.size else np.zeros((endog.shape[0], 0)), 2)
        if bx.shape[0] != endog.shape[0] or shock.shape[0] != endog.shape[0]:
            raise ValueError("endog, shock and bx must have the same number of rows")
        if not 1 <= endog.shape[1] <= MAX_SIGN or bx.shape[1] > MAX_SIGN:
            raise ValueError("at most 5 responses and 5 controls")
        signs = np.ascontiguousarray(sign_restr, dtype=float).ravel()
        if signs.size != endog.shape[1]:
            raise ValueError("one sign restriction per response")
        if len(settings) != N_SETTINGS:
            raise ValueError(f"settings must have {N_SETTINGS} entries")
        T, N = endog.shape
        dummies = _fortran(np.zeros((T, 0)) if dummies is None else dummies, 2)
        dummy_eq = _fortran(np.zeros((N, dummies.shape[1])) if dummy_eq is None else dummy_eq, 2)
        if dummies.shape[0] != T or dummies.shape[1] > MAX_DUMMIES or dummy_eq.shape != (N, dummies.shape[1]):
            raise ValueError(f"dummies must be T x d and dummy_eq N x d, with d at most {MAX_DUMMIES}")

        # Keep references to every buffer the C code reads until it returns.
        keep = [endog, shock, bx, dummies]
        e_endog = lib.emxCreateWrapper_real_T(_ptr(endog), endog.shape[0], endog.shape[1])
        e_shock = lib.emxCreateWrapper_real_T(_ptr(shock), shock.shape[0], 1)
        e_bx = lib.emxCreateWrapper_real_T(_ptr(bx), bx.shape[0], bx.shape[1])
        sign_buf = (ctypes.c_double * MAX_SIGN)(*signs.tolist())
        sign_size = (ctypes.c_int * 1)(signs.size)
        settings_buf = (ctypes.c_double * N_SETTINGS)(*[float(x) for x in settings])
        e_dummies = lib.emxCreateWrapper_real_T(_ptr(dummies), T, dummies.shape[1])
        eq_buf = (ctypes.c_double * (MAX_SIGN * MAX_DUMMIES))(*dummy_eq.ravel(order="F").tolist())
        eq_size = (ctypes.c_int * 2)(N, dummies.shape[1])
        summary = (ctypes.c_double * N_SUMMARY)()
        e_out = EmxPtr()
        lib.emxInitArray_real_T(ctypes.byref(e_out), 2)

        callback = CProgress(progress) if progress else CProgress(lambda g, total: None)
        lib.blp_set_progress_callback(callback)
        try:
            lib.blp_webtool_entry(e_endog, e_shock, e_bx, sign_buf, sign_size, settings_buf, e_dummies, eq_buf, eq_size,
                                  e_out, summary)
            rows, cols = e_out.contents.size[0], e_out.contents.size[1]
            data = np.ctypeslib.as_array(e_out.contents.data, shape=(rows * cols,)) if rows * cols else np.zeros(0)
            R = data.reshape((rows, cols), order="F").copy()
            S = np.array(summary[:], dtype=float)
        finally:
            lib.blp_set_progress_callback(CProgress(lambda g, total: None))
            for e in (e_endog, e_shock, e_bx, e_dummies, e_out):
                lib.emxDestroyArray_real_T(e)
            del keep, callback
        return R, S


def _fortran(a: np.ndarray, ndim: int) -> np.ndarray:
    a = np.asarray(a, dtype=float)
    if a.ndim != ndim:
        raise ValueError(f"expected a {ndim}-D array")
    return np.asfortranarray(a)


def _ptr(a: np.ndarray):
    return a.ctypes.data_as(ctypes.POINTER(ctypes.c_double))
