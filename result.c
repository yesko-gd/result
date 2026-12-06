#include "result.h"

#include <stdio.h>
#include <string.h>

void _result_print(const Result *result) {
    if (!result_is_err(*result)) {
        printf("OK\n");
        return;
    }

    fprintf(stderr, "Error");
    if (result->message) {
        fprintf(stderr, ": %s", result->message);
    }
    putc('\n', stderr);

#ifndef NDEBUG
    fprintf(stderr, "Stack trace (most recent call first):\n");
    for (size_t i = 0; i < RESULT_STACK_SIZE; i++) {
        char *entry = result->stack[i];
        if (!entry) {
            break;
        }

        fprintf(stderr, "\t%s\n", entry);
    }
#endif
}

Result _result_pass(Result result, const char *func, const char *file, int line) {
#ifndef NDEBUG
    if (!result_is_err(result)) {
        return result;
    }

    for (size_t i = 0; i < RESULT_STACK_SIZE; i++) {
        if (result.stack[i]) {
            continue;
        }
        result.stack[i] = _result_new_printf_stack_entry(func, file, line);
        break;
    }

#else
    (void)(func);
    (void)(file);
    (void)(line);
#endif
    return result;
}
