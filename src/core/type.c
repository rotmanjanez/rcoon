#include "type.h"

#include <assert.h>
#include <string.h>

struct type int_type(unsigned char width) {
    return (struct type){TYPE_INTEGRAL, width};
}

struct type void_type() {
    return (struct type){TYPE_VOID, 0};
}

void type_print(FILE *restrict f, const struct type *ty) {
    int kind = ty->kind;
    assert(kind > TYPE_UNKNOWN && kind < TYPE_END && "Invalid type kind");

    const char *names[] = {"UNKNOWN", "void", "ptr", "i", "END"};

    fprintf(f, "%s", names[kind]);
    if (kind == TYPE_INTEGRAL)
        fprintf(f, "%u", ty->width);
}