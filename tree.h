//
// Created by zakatinstepan on 12.03.2026.
//

#ifndef TREE_H
#define TREE_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"
#include <stdio.h>
#include "stack_int.h"

#ifdef _WIN32
    #define strtok_universal strtok_s
#else
    #define strtok_universal strtok_r
#endif


typedef enum {
    TREE_OK,
    TREE_NULL,
    TREE_INVALID_PATH,
    TREE_ALLOC_FAILED,
    TREE_CHILD_EXISTS,
    TREE_INVALID_NAME
} TreeStatus;

#define DEFINE_TREE(postfix, T) \
    typedef struct Node_##postfix Node_##postfix; \
    typedef Node_##postfix* Tree_##postfix; \
    struct Node_##postfix { \
        T data; \
        Tree_##postfix* children;\
        size_t num_children; \
        size_t cap_children; \
        char* name; \
    }; \
    DEFINE_STACK(tree_##postfix, Tree_##postfix); \
    Tree_##postfix init_tree_##postfix(const char* name, T data, size_t cap_children); \
    TreeStatus destroy_tree_##postfix(Tree_##postfix tree); \
    TreeStatus _expand_tree_children_##postfix(Tree_##postfix tree, size_t new_cap); \
    TreeStatus resize_tree_children_##postfix(Tree_##postfix tree, size_t new_num); \
    TreeStatus push_child_tree_##postfix(Tree_##postfix* tree, Tree_##postfix child); \
    TreeStatus remove_tree_by_path_##postfix(Tree_##postfix tree, const char* path); \
    TreeStatus get_tree_by_path_##postfix(Tree_##postfix tree, const char* path, Tree_##postfix* output); \
    TreeStatus get_child_by_index_##postfix(Tree_##postfix tree, size_t index, Tree_##postfix* output); \
    void print_tree_##postfix(Tree_##postfix tree, void (*print_func)(const char* name, T data));

#define IMPLEMENT_TREE(postfix, T) \
    IMPLEMENT_STACK(tree_##postfix, Tree_##postfix); \
    Tree_##postfix init_tree_##postfix(const char* name, T data, size_t cap_children) { \
        if (cap_children == 0) cap_children = 2;\
        Tree_##postfix tree = malloc(sizeof(Node_##postfix)); \
        if (tree == NULL) return NULL; \
        tree->children = (Tree_##postfix*) malloc(sizeof(Tree_##postfix) * cap_children); \
        if (tree->children == NULL) { \
            free(tree); \
            return NULL; \
        } \
        \
        tree->name = name ? strdup(name) : strdup(""); \
        if (tree->name == NULL) { \
            free(tree); \
            free(tree->children); \
            return NULL; \
        } \
        tree->data = data; \
        tree->num_children = 0; \
        tree->cap_children = cap_children;\
        return tree; \
    } \
    \
    TreeStatus destroy_tree_##postfix(Tree_##postfix tree) { \
        if (tree == NULL) return TREE_NULL; \
        Stack_tree_##postfix* stack = init_stack_tree_##postfix(1); \
        if (stack == NULL) return TREE_ALLOC_FAILED; \
        StackStatus res = push_stack_tree_##postfix(stack, tree); \
        if (res != STACK_OK) { \
            destroy_stack_tree_##postfix(stack); \
            return TREE_ALLOC_FAILED; \
        } \
        Tree_##postfix cur_tree; \
        bool empty; \
        is_empty_stack_tree_##postfix(stack, &empty);\
        while (!empty) { \
            StackStatus pop_status = pop_stack_tree_##postfix(stack, &cur_tree); \
            if (pop_status != STACK_OK) break; \
            for (size_t i = 0; i < cur_tree->num_children; i++) { \
                Tree_##postfix child = cur_tree->children[i]; \
                StackStatus res_p = push_stack_tree_##postfix(stack, child); \
                if (res_p != STACK_OK) { \
                    destroy_stack_tree_##postfix(stack); \
                    return TREE_ALLOC_FAILED; \
                } \
            } \
            free(cur_tree->children); \
            free(cur_tree->name); \
            free(cur_tree); \
            is_empty_stack_tree_##postfix(stack, &empty); \
        } \
        destroy_stack_tree_##postfix(stack); \
        return TREE_OK; \
    } \
    \
    TreeStatus _expand_tree_children_##postfix(Tree_##postfix tree, size_t new_cap) { \
        if (tree == NULL) return TREE_NULL; \
        if (tree->cap_children >= new_cap) return TREE_OK; \
        Tree_##postfix* children = realloc(tree->children, sizeof(Tree_##postfix) * new_cap); \
        if (children == NULL) return TREE_ALLOC_FAILED; \
        tree->children = children; \
        tree->cap_children = new_cap; \
        return TREE_OK; \
    } \
    \
    TreeStatus resize_tree_children_##postfix(Tree_##postfix tree, size_t new_num) { \
        if (tree == NULL) return TREE_NULL; \
        if (tree->cap_children <= new_num) { \
            TreeStatus res_ex =  _expand_tree_children_##postfix(tree, new_num); \
            if (res_ex != TREE_OK) return res_ex; \
        } \
        tree->num_children = new_num; \
        return TREE_OK; \
    } \
    \
    TreeStatus push_child_tree_##postfix(Tree_##postfix* tree, Tree_##postfix child) { \
        if (tree == NULL || child == NULL) return TREE_NULL; \
        if (strchr(child->name, '/') != NULL) return TREE_INVALID_NAME; \
        if (*tree == NULL) { \
            *tree = child; \
            return TREE_OK; \
        } \
        size_t num = (*tree)->num_children; \
        for (size_t i = 0; i < num; i++) { \
            Tree_##postfix cur_child = (*tree)->children[i]; \
            if (strcmp(child->name, cur_child->name) == 0) return TREE_CHILD_EXISTS; \
        } \
        if (num >= (*tree)->cap_children) { \
            TreeStatus res_e = _expand_tree_children_##postfix((*tree), num * 2); \
            if (res_e != TREE_OK) return res_e; \
        } \
        (*tree)->children[(*tree)->num_children++] = child; \
        return TREE_OK; \
    } \
    \
    TreeStatus remove_tree_by_path_##postfix(Tree_##postfix tree, const char* path) { \
        if (tree == NULL || path == NULL) return TREE_NULL; \
        if (strcmp(path, "/") == 0 || strcmp(path, "") == 0) return TREE_INVALID_PATH; \
        char* path_copy = strdup(path); \
        if (path_copy == NULL) return TREE_ALLOC_FAILED; \
        Tree_##postfix parent = NULL; \
        Tree_##postfix current = tree; \
        size_t child_index = 0; \
        char* ctx; \
        char* token = strtok_universal(path_copy, "/", &ctx); \
        char* last_token = NULL; \
        while (token != NULL) { \
            last_token = token; \
            if (token != NULL) { \
                parent = current; \
                bool found = false; \
                for (size_t i = 0; i < current->num_children; i++) { \
                    if (strcmp(current->children[i]->name, last_token) == 0) { \
                        current = current->children[i]; \
                        child_index = i; \
                        found = true; \
                        break; \
                    } \
                } \
                \
                if (!found) { \
                    free(path_copy); \
                    return TREE_INVALID_PATH; \
                } \
            } \
        token = strtok_universal(NULL, "/", &ctx); \
        } \
        \
        if (parent == NULL) { \
            free(path_copy); \
            return TREE_INVALID_PATH; \
        } \
        \
        destroy_tree_##postfix(parent->children[child_index]); \
        \
        for (size_t j = child_index; j < parent->num_children - 1; j++) { \
            parent->children[j] = parent->children[j + 1]; \
        } \
        parent->num_children--; \
        \
        free(path_copy); \
        return TREE_OK; \
    } \
    \
    TreeStatus get_tree_by_path_##postfix(Tree_##postfix tree, const char* path, Tree_##postfix* output) { \
        if (tree == NULL || path == NULL || output == NULL) return TREE_NULL; \
        if (strcmp(path, "/") == 0 || strcmp(path, "") == 0) { \
            *output = tree; \
            return TREE_OK; \
        } \
        char* path_copy = strdup(path); \
        if (path_copy == NULL) return TREE_ALLOC_FAILED; \
        char* ctx; \
        Tree_##postfix cur_tree = tree; \
        char* token = strtok_universal(path_copy, "/", &ctx); \
        if (strcmp(token, cur_tree->name) == 0) { \
            *output = cur_tree; \
            return TREE_OK; \
        } \
        while(token != NULL) { \
            bool found = false; \
            for (size_t i = 0; i < cur_tree -> num_children; i++) { \
                Tree_##postfix child = cur_tree->children[i]; \
                if (strcmp(child->name, token) == 0) { \
                    found = true; \
                    cur_tree = child; \
                    break; \
                } \
            } \
            if (!found) return TREE_INVALID_PATH; \
            token = strtok_universal(NULL, "/", &ctx); \
        } \
        *output = cur_tree; \
        free(path_copy); \
        return TREE_OK; \
    } \
    \
    TreeStatus get_child_by_index_##postfix(Tree_##postfix tree, size_t index, Tree_##postfix* output) { \
        if (tree == NULL || output == NULL) return TREE_NULL; \
        if (tree -> num_children <= index) return TREE_INVALID_PATH; \
        *output = tree->children[index]; \
        return TREE_OK; \
    } \
    \
    void print_tree_##postfix(Tree_##postfix tree, void (*print_func)(const char* name, T data)) { \
        if (tree == NULL) { \
            printf("The fastest segfault"); \
            return; \
        } \
        Stack_tree_##postfix* node_stack = init_stack_tree_##postfix(8); \
        Stack_int* depth_stack = init_stack_int(8); \
        \
        push_stack_tree_##postfix(node_stack, tree); \
        push_stack_int(depth_stack, 0); \
        \
        Tree_##postfix current; \
        int depth; \
        \
        bool empty = false; \
        is_empty_stack_tree_##postfix(node_stack, &empty); \
        while (!empty) { \
            pop_stack_tree_##postfix(node_stack, &current); \
            pop_stack_int(depth_stack, &depth); \
            \
            for (int i = 1; i < depth; i++) { \
                printf("|  "); \
            } \
            if (depth > 0) printf("|- "); \
            print_func(current->name, current->data); \
            printf("\n"); \
            for(int i = 0; i < current->num_children; i++) { \
                push_stack_tree_##postfix(node_stack, current->children[i]); \
                push_stack_int(depth_stack, depth + 1); \
            } \
            is_empty_stack_tree_##postfix(node_stack, &empty); \
        } \
        destroy_stack_tree_##postfix(node_stack); \
        destroy_stack_int(depth_stack); \
    }

#endif //TREE_H
