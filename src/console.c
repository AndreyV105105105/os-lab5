 #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include <errno.h>
#include <math.h>
#include "console.h"

static const char separators[] = " \t\r\n\v\f";

static int read_line(char **line, size_t *capacity){
    size_t length = 0;
    int c;
    while((c = getchar()) != EOF){
        if (c == '\0'){
            fprintf(stderr, "ERROR: NUL byte in command\n");
            return -1;
        }
        if (length + 1 >= *capacity){
            if (*capacity > SIZE_MAX / 2){
                fprintf(stderr, "ERROR: command is too long\n");
                return -1;
            }
            size_t next = *capacity ? *capacity * 2 : 128;
            char *buffer = realloc(*line, next);
            if (buffer == NULL){
                fprintf(stderr, "ERROR: cannot allocate input buffer\n");
                return -1;
            }
            *line = buffer;
            *capacity = next;
        }
        if (c == '\n'){
            break;
        }
        (*line)[length++] = (char)c;
    }
    if (ferror(stdin)){
        perror("stdin");
        return -1;
    }
    if (c == EOF && length == 0){
        return 0;
    }
    (*line)[length] = '\0';
    return 1;
}

static int parse_float(const char *token, float *value){
    if (token == NULL){
        return 0;
    }
    char *end;
    errno = 0;
    *value = strtof(token, &end);
    return end != token && *end == '\0' && errno != ERANGE && isfinite(*value);
}

static void run_derivative(const Contract *contract){
    float a, h;
    const char *point = strtok(NULL, separators);
    const char *step = strtok(NULL, separators);
    if (!parse_float(point, &a) || !parse_float(step, &h) ||
        h == 0.0f || strtok(NULL, separators) != NULL){
        fprintf(stderr, "ERROR: expected 1 A deltaX (finite numbers, deltaX != 0)\n");
        return;
    }
    printf("Derivative = %.9g\n", (double)contract->derivative(a, h));
}

static int run_sort(const Contract *contract){
    size_t count = 0, capacity = 0;
    int *array = NULL;
    for(char *token = strtok(NULL, separators); token != NULL; token = strtok(NULL, separators)){
        char *end;
        errno = 0;
        long value = strtol(token, &end, 10);
        if (end == token || *end != '\0' || errno == ERANGE || value < INT_MIN || value > INT_MAX){
            fprintf(stderr, "ERROR: expected integers after 2\n");
            free(array);
            return 0;
        }
        if (count + 1 >= capacity){
            if (capacity > SIZE_MAX / sizeof(*array) / 2){
                fprintf(stderr, "ERROR: array is too large\n");
                free(array);
                return -1;
            }
            size_t next = capacity ? capacity * 2 : 16;
            int *buffer = realloc(array, next * sizeof(*array));
            if (buffer == NULL){
                fprintf(stderr, "ERROR: cannot allocate array\n");
                free(array);
                return -1;
            }
            array = buffer;
            capacity = next;
        }
        if (count == INT_MAX){
            fprintf(stderr, "ERROR: array is too large\n");
            free(array);
            return -1;
        }
        array[++count] = (int)value;
    }
    if (count == 0){
        fprintf(stderr, "ERROR: expected at least one integer after 2\n");
        return 0;
    }
    array[0] = (int)count;
    int *sorted = contract->sort(array);
    printf("Sorted:");
    for(size_t i = 1; i <= count; i++){
        printf(" %d", sorted[i]);
    }
    putchar('\n');
    free(array);
    return 0;
}

int run_console(Contract *contract, void (*switch_library)(void *), void *context){
    char *line = NULL;
    size_t capacity = 0;
    int rc;

    while((rc = read_line(&line, &capacity)) == 1){
        char *command = strtok(line, separators);
        if (command == NULL){
            continue;
        }
        if (strcmp(command, "1") == 0){
            run_derivative(contract);
        }
        else if (strcmp(command, "2") == 0){
            if (run_sort(contract) != 0){
                rc = -1;
                break;
            }
        }
        else if (strcmp(command, "0") == 0 && strtok(NULL, separators) == NULL){
            if (switch_library != NULL){
                switch_library(context);
            }
            else{
                fprintf(stderr, "ERROR: command 0 is available only in runtime.exe\n");
            }
        }
        else{
            fprintf(stderr, "ERROR: unknown command\n");
        }
        if (fflush(stdout) == EOF || ferror(stdout)){
            perror("stdout");
            rc = -1;
            break;
        }
    }
    free(line);
    return rc == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
