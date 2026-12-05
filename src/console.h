#ifndef CONSOLE_H
#define CONSOLE_H

#include "contracts.h"

int run_console(Contract *contract, void (*switch_library)(void *), void *context);

#endif
