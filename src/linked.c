#include <stdio.h>
#include "console.h"

int main(void){
    Contract contract = {Derivative, Sort};
    puts("Implementation 1 (linked). Commands: 1 A deltaX; 2 n1 n2 ...");
    return run_console(&contract, NULL, NULL);
}
