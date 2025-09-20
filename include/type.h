#ifndef RACCOON_TYPE_H
#define RACCOON_TYPE_H

#include <stdio.h>

enum typeKind {
    TYPE_UNKNOWN,
    TYPE_VOID,
    TYPE_PTR,
    TYPE_INTEGRAL,
    TYPE_END,
};

struct type {
    enum typeKind kind;
    unsigned char width;
};

struct type int_type(unsigned char width);

struct type void_type();

void type_print(FILE *f, const struct type *ty);

#endif