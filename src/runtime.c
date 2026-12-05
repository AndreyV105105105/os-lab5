#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "console.h"

static const char *const paths[] = {".\\impl1.dll", ".\\impl2.dll"};

typedef struct {
    HMODULE module;
    Contract contract;
    int index;
} Library;

static void print_error(const char *operation, const char *path){
    DWORD code = GetLastError();
    fprintf(stderr, "ERROR: %s(%s), Windows code %lu\n",
            operation, path, (unsigned long)code);
}

static int close_module(HMODULE module, const char *path){
    if (!FreeLibrary(module)){
        print_error("FreeLibrary", path);
        return -1;
    }
    return 0;
}

static int load_library(Library *lib, int index){
    const char *path = paths[index];
    HMODULE module = LoadLibraryA(path);
    if (module == NULL){
        print_error("LoadLibraryA", path);
        return -1;
    }

    FARPROC derivative = GetProcAddress(module, "Derivative");
    if (derivative == NULL){
        print_error("GetProcAddress Derivative", path);
        close_module(module, path);
        return -1;
    }
    FARPROC sort = GetProcAddress(module, "Sort");
    if (sort == NULL){
        print_error("GetProcAddress Sort", path);
        close_module(module, path);
        return -1;
    }
    if (lib->module != NULL && close_module(lib->module, paths[lib->index]) != 0){
        close_module(module, path);
        return -1;
    }
    lib->module = module;
    lib->contract.derivative = (DerivativeFn *)(void (*)(void))derivative;
    lib->contract.sort = (SortFn *)(void (*)(void))sort;
    lib->index = index;
    printf("Implementation %d (%s)\n", index + 1, path);
    return 0;
}

static void switch_library(void *context){
    Library *lib = context;
    if (load_library(lib, 1 - lib->index) != 0){
        fprintf(stderr, "Implementation %d remains active\n", lib->index + 1);
    }
}

int main(void){
    Library lib = {0};
    if (load_library(&lib, 0) != 0){
        return EXIT_FAILURE;
    }
    puts("Commands: 0 switch; 1 A deltaX; 2 n1 n2 ...");
    int result = run_console(&lib.contract, switch_library, &lib);
    if (close_module(lib.module, paths[lib.index]) != 0){
        result = EXIT_FAILURE;
    }
    return result;
}
