#include "node.h"

struct node* node_create(node_id_t id) {
    struct node* node = malloc(sizeof(struct node));
    if (!node) {
        // Handle memory allocation failure
        return NULL;
    }
    node->id = id;
    // Initialize other fields
    return node;
}

void node_destroy(struct node* node) {
    free(node);
}
