#include "raft.h"
#include "node.h"
#include "log.h"

void raft_init(struct raft* raft, const struct raft_config* config) {
    raft->state = FOLLOWER;
    raft->term = 0;
    raft->voted_for = 0;
    raft->log = log_init();
}

void raft_destroy(struct raft* raft) {
    log_destroy(raft->log);
}

void raft_send_message(struct raft* raft, node_id_t to_id, const void* message) {
    // Implement message sending logic
}
