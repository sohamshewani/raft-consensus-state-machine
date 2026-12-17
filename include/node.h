#ifndef NODE_H
#define NODE_H

#include <stdbool.h>
#include <stdint.h>

// Node configuration
struct node {
    node_id_t id;
    // Other configuration fields
};

// Functions
struct node* node_create(node_id_t id);
void node_destroy(struct node* node);

#endif // NODE_H
