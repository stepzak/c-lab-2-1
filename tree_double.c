//
// Created by zakatinstepan on 12.03.2026.
//

#include "tree_double.h"

IMPLEMENT_TREE(double, double)

void print_tree_double_fn(const char* name, double value) {
    printf("%s(%lf)", name, value);
}