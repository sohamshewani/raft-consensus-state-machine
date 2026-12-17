#ifndef LOG_H
#define LOG_H

#include <stdbool.h>
#include <stdint.h>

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
void log_init(struct raft_log* log);
void log_destroy(struct raft_log* log);
void log_append(struct raft_log* log, const struct raft_log_entry* entry);
struct raft_log_entry* log_get(struct raft_log* log, size_t index);

#endif // LOG_H
