#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "raft.h"
#include "node.h"
#include "log.h"

int main(int argc, char *argv[]) {
	// Initialize the raft cluster
	struct raft_cluster *cluster = raft_cluster_init();
	if (!cluster) {
		fprintf(stderr, "Failed to initialize the raft cluster\n");
		return 1;
	}
	
	// Add nodes to the cluster
	if (argc > 1) {
		for (int i = 1; i < argc; i++) {
			char *node_name = argv[i];
			if (!raft_cluster_add_node(cluster, node_name)) {
				fprintf(stderr, "Failed to add node %s to the cluster\n", node_name);
				return 1;
			}
		}
	}
	
	// Start the raft consensus
	if (!raft_consensus_start(cluster)) {
		fprintf(stderr, "Failed to start raft consensus\n");
		return 1;
	}
	
	// Run the raft consensus
	while (1) {
		raft_consensus_run(cluster);
	}
	
	// Clean up
	raft_cluster_clean(cluster);
	return 0;
}