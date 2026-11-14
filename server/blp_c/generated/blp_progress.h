/* Progress reporting hook for the MATLAB Coder generated BLP sampler.
 *
 * BLP_gibbs_linear_core.m calls blp_progress(g, total) through coder.ceval
 * every `print_every` Gibbs draws when it runs as generated code. A host
 * (the Python backend) can register a callback to receive those updates.
 */
#ifndef BLP_PROGRESS_H
#define BLP_PROGRESS_H

#ifdef _WIN32
#define BLP_EXPORT __declspec(dllexport)
#else
#define BLP_EXPORT __attribute__((visibility("default")))
#endif

typedef void (*blp_progress_callback)(int g, int total);

BLP_EXPORT void blp_set_progress_callback(blp_progress_callback cb);
BLP_EXPORT void blp_progress(int g, int total);

#endif
