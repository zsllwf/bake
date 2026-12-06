
#include "filespot.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

enum {
    NODE_UNVISITED,
    NODE_VISITING,
    NODE_VISITED
};

static int *node_states;

void make_node(node_t *node,
               char *target, char *command,
               char **requires, int requires_count) {
    node->target = target;
    node->command = command;
    node->requires = requires;
    node->requires_count = requires_count;
}

static int find_node(nodes_t *nodes, const char *target) {
    for (int i = 0; i < nodes->count; i++) {
        if (strcmp(nodes->nodes[i].target, target) == 0) {
            return i;
        }
    }

    return -1;
}

static int check_needs_rebuild(node_t *node) {
    struct stat target_stat;

    if (stat(node->target, &target_stat) != 0)
        return 1;

    for (int i = 0; i < node->requires_count; i++) {
        struct stat file_stat;

        if (stat(node->requires[i], &file_stat) != 0) {
            fprintf(stderr, "Missing dependency: %s\n",
                    node->requires[i]);
            exit(EXIT_FAILURE);
        }

        if (file_stat.st_mtime > target_stat.st_mtime)
            return 1;
    }

    return 0;
}

static void build_node(nodes_t *nodes, int index) {
    node_t *node = &nodes->nodes[index];

    if (node_states[index] == NODE_VISITING) {
        fprintf(stderr, "Fatal: dependency cycle involving %s\n",
                node->target);
        exit(EXIT_FAILURE);
    }

    if (node_states[index] == NODE_VISITED)
        return;

    node_states[index] = NODE_VISITING;

    // Build dependencies first.
    for (int i = 0; i < node->requires_count; i++) {
        int dependency = find_node(nodes, node->requires[i]);

        if (dependency >= 0) {
            build_node(nodes, dependency);
        } else {
            struct stat st;

            if (stat(node->requires[i], &st) != 0) {
                fprintf(stderr, "Missing dependency: %s\n",
                        node->requires[i]);
                exit(EXIT_FAILURE);
            }
        }
    }

    if (check_needs_rebuild(node)) {
        printf("Executing command: %s\n", node->command);

        int ret = system(node->command);

        if (ret != 0) {
            fprintf(stderr, "Command failed: %s\n",
                    node->command);
            exit(EXIT_FAILURE);
        }
    } else {
        printf("No rebuild needed for %s\n", node->target);
    }

    node_states[index] = NODE_VISITED;
}

void build_tree(node_t *node, nodes_t *nodes) {
    int index = (int)(node - nodes->nodes);

    if (index < 0 || index >= nodes->count) {
        fprintf(stderr, "Fatal: node does not belong to graph\n");
        exit(EXIT_FAILURE);
    }

    node_states = calloc(nodes->count, sizeof(int));

    if (!node_states) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    build_node(nodes, index);

    free(node_states);
    node_states = NULL;
}
