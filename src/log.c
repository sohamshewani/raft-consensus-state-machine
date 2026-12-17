#include "log.h"

void log_init(struct raft_log* log) {
    log->entries = NULL;
    log->entry_count = 0;
}

void log_destroy(struct raft_log* log) {
    free(log->entries);
    log->entries = NULL;
    log->entry_count = 0;
}

void log_append(struct raft_log* log, const struct raft_log_entry* entry) {
    // Append entry to log
}

struct raft_log_entry* log_get(struct raft_log* log, size_t index) {
    // Retrieve entry from log
    return NULL;
}
