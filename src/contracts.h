#ifndef CONTRACTS_H
#define CONTRACTS_H

#include <stddef.h>

#if defined(BUILD_DLL)
#define CONTRACT_API __declspec(dllexport)
#elif defined(USE_IMPORT)
#define CONTRACT_API __declspec(dllimport)
#else
#define CONTRACT_API
#endif

typedef float DerivativeFn(float A, float deltaX);
typedef int *SortFn(int *array);

CONTRACT_API DerivativeFn Derivative;
CONTRACT_API SortFn Sort;

typedef struct {
    DerivativeFn *derivative;
    SortFn *sort;
} Contract;

#endif
