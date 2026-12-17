#ifndef RAFT_H
#define RAFT_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Node ID type
typedef uint32_t node_id_t;

// Raft server state
enum raft_state {
    FOLLOWER,
    CANDIDATE,
    LEADER
};

// Raft configuration
struct raft_config {
    node_id_t my_id;
    node_id_t* nodes;
    size_t node_count;
};

// Raft server
struct raft {
    enum raft_state state;
    node_id_t term;
    node_id_t voted_for;
    struct raft_log* log;
};

// Log entry
struct raft_log_entry {
    node_id_t term;
    size_t index;
    // Additional data
};

// Log
struct raft_log {
    struct raft_log_entry* entries;
    size_t entry_count;
};

// Functions
void raft_init(struct raft* raft, const struct raft_config* config);
void raft_destroy(struct raft* raft);
void raft_send_message(struct raft* raft, node_id_t to_id, const void* message);

#endif // RAFT_H
