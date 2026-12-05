#include <math.h>
#include "contracts.h"

float Derivative(float A, float deltaX){
    double x = A, h = deltaX;
    if (!isfinite(x) || !isfinite(h) || h == 0.0){
        return NAN;
    }
    return (float)((cos(x + h) - cos(x - h)) / (2.0 * h));
}

static void quicksort(int *values, int left, int right){
    while(left < right){
        int i = left, j = right;
        int pivot = values[left + (right - left) / 2];
        while(i <= j){
            while(values[i] < pivot){
                i++;
            }
            while(values[j] > pivot){
                j--;
            }
            if (i <= j){
                int tmp = values[i];
                values[i++] = values[j];
                values[j--] = tmp;
            }
        }

        if (j - left < right - i){
            quicksort(values, left, j);
            left = i;
        }
        else{
            quicksort(values, i, right);
            right = j;
        }
    }
}

int *Sort(int *array){
    if (array == NULL){
        return NULL;
    }
    if (array[0] > 1){
        quicksort(array + 1, 0, array[0] - 1);
    }
    return array;
}
