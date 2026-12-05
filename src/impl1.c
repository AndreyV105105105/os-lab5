#include <math.h>
#include "contracts.h"

float Derivative(float A, float deltaX){
    double x = A, h = deltaX;
    if (!isfinite(x) || !isfinite(h) || h == 0.0){
        return NAN;
    }
    return (float)((cos(x + h) - cos(x)) / h);
}

int *Sort(int *array){
    if (array == NULL){
        return NULL;
    }
    if (array[0] < 2){
        return array;
    }
    int *values = array + 1;
    for(int end = array[0] - 1; end > 0; end--){
        int swapped = 0;
        for(int i = 0; i < end; i++){
            if (values[i] > values[i + 1]){
                int tmp = values[i];
                values[i] = values[i + 1];
                values[i + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped){
            break;
        }
    }
    return array;
}
