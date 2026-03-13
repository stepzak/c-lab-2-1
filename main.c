#include <stdio.h>
#include <string.h>
#include "tree_double.h"

int count_leaves(Tree_double tree) {
    if (tree == NULL) return 0;

    int count = 0;
    Stack_tree_double* stack = init_stack_tree_double(8);
    if (stack == NULL) return -1;

    push_stack_tree_double(stack, tree);
    bool empty;
    is_empty_stack_tree_double(stack, &empty);

    while (!empty) {
        Tree_double node;
        pop_stack_tree_double(stack, &node);

        if (node->num_children == 0) {
            count++;
        } else {
            for (size_t i = 0; i < node->num_children; i++) {
                Tree_double child;
                if (get_child_by_index_double(node, i, &child) != TREE_OK) {
                    destroy_stack_tree_double(stack);
                    return -1;
                }
                push_stack_tree_double(stack, child);
            }
        }

        is_empty_stack_tree_double(stack, &empty);
    }

    destroy_stack_tree_double(stack);
    return count;
}

void print_help() {
    printf("\n");
    printf("AVAILABLE COMMANDS:\n");
    printf("add <path> <value> - add a node\n");
    printf("rm <path> - remove a node\n");
    printf("show - show the tree\n");
    printf("leaves - total number of leaves\n");
    printf("help - ...\n");
    printf("exit - kind of self-explanatory\n");
    printf("\n");
}

int main() {
    Tree_double tree = NULL;

    char input[256];
    double value;

   printf("Enter 'help' to get available commands: \n");

    while (1) {
        char path[200];
        char cmd[50];
        printf("> ");

        if (fgets(input, sizeof(input), stdin) == NULL) break;
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0) continue;

        if (sscanf(input, "%s", cmd) != 1) continue;

        if (strcmp(cmd, "leaves") == 0 ) {
            int count = count_leaves(tree);
            if (count == -1) {
                printf("Error: most likely OOM");
            }
            else {
                printf("Total number of leaves: %d\n", count);
            }
            continue;
        }

        if (strcmp(cmd, "exit") == 0) {
            break;
        }
        if (strcmp(cmd, "help") == 0) {
            print_help();
        }
        else if (strcmp(cmd, "show") == 0) {
            printf("\n");
            print_tree_double(tree, print_tree_double_fn);
            printf("\n");

        }
        else if (strcmp(cmd, "add") == 0) {
            if (sscanf(input, "%s %s %lf", cmd, path, &value) == 3) {
                char* last_slash = strrchr(path, '/');
                if (last_slash == NULL) {
                    printf("Error: use absolute paths that start with '/'\n");
                    continue;
                }

                *last_slash = '\0';
                char* parent_path = path;
                char* name = last_slash + 1;

                if (strlen(parent_path) == 0) parent_path = "/";

                Tree_double parent = NULL;
                if (strcmp(parent_path, "/") == 0) {
                    parent = tree;
                } else {
                    if (get_tree_by_path_double(tree, parent_path, &parent) != TREE_OK) {
                        printf("Error: parent path '%s' not fount\n", parent_path);
                        continue;
                    }
                }

                Tree_double new_node = init_tree_double(name, value, 2);
                if (new_node == NULL) {
                    printf("Error: could not init a new node(most likely OOM)\n");
                    continue;
                }

                TreeStatus status = push_child_tree_double(&parent, new_node);
                switch (status) {
                    case TREE_OK:
                        if (tree == NULL) tree = parent;
                    printf("Successfully added node '%s' with value %.2lf\n", name, value);
                    break;
                    case TREE_INVALID_NAME:
                        printf("Error: invalid name '%s'\n", name);
                    destroy_tree_double(new_node);
                    break;
                    case TREE_ALLOC_FAILED:
                        printf("Error: memory allocation failed\n");
                    destroy_tree_double(new_node);
                    break;
                    case TREE_CHILD_EXISTS:
                        printf("Error: child '%s' already exists\n", name);
                    destroy_tree_double(new_node);
                    break;
                    default:
                        printf("Error: unknown error\n");
                    destroy_tree_double(new_node);
                    break;
                }
            } else {
                printf("Usage: add <path> <value>\n");
            }
        }
        else if (strcmp(cmd, "rm") == 0) {
            if (tree == NULL) {
                printf("Segfault(tree is empty lol)\n");
                continue;
            }

            if (sscanf(input, "%s %s", cmd, path) == 2) {
                if (remove_tree_by_path_double(tree, path) == TREE_OK) {
                    printf("Node '%s' removed\n", path);
                    Tree_double temp;
                    if (get_tree_by_path_double(tree, "/", &temp) != TREE_OK) {
                        tree = NULL;
                    }
                } else {
                    printf("Error: path '%s' not found \n", path);
                }
            } else {
                printf("Usage: rm <path>\n");
            }
        }
        else {
            printf("Unknown command: %s\n", cmd);
        }
    }

    if (tree != NULL) {
        destroy_tree_double(tree);
    }
    printf("Goodbye!\n");
    return 0;
}