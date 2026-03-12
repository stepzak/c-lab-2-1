//
// Created by zakatinstepan on 12.03.2026.
//
#include "tree.h"

#include <stdlib.h>

Tree init_tree(double value) {
    Tree t = malloc(sizeof(Node));
    t->value = value;
    return t;
}

void destroy_tree(Tree t) {
    free(t);
}