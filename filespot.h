
#ifndef FILESPOT_H
#define FILESPOT_H

typedef struct {
    char *command;
    char *target;

    char **requires;
    int requires_count;
} node_t;

typedef struct {
    node_t *nodes;
    int count;
} nodes_t;

void make_node(node_t *node,
               char *target, char *command,
               char **requires, int requires_count);

void build_tree(node_t *node, nodes_t *nodes);

#endif
