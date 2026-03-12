//
// Created by zakatinstepan on 12.03.2026.
//

#ifndef TREE_H
#define TREE_H

typedef struct Node Node;

typedef Node* Tree;

struct Node {
    Tree* children;
    double value;
};

Tree init_tree(double value);
void destroy_tree(Tree t);

#endif //TREE_H
