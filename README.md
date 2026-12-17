# raft-consensus-state-machine

## Badges, Executive Overview & Problem Statement

[![Build Status](https://travis-ci.org/AlibabaCloud-DevOps/raft-consensus-state-machine.svg?branch=master)](https://travis-ci.org/AlibabaCloud-DevOps/raft-consensus-state-machine)
[![codecov](https://codecov.io/gh/AlibabaCloud-DevOps/raft-consensus-state-machine/branch/master/graph/badge.svg)](https://codecov.io/gh/AlibabaCloud-DevOps/raft-consensus-state-machine)
[![Documentation Status](https://readthedocs.org/projects/raft-consensus-state-machine/badge/?version=latest)](https://raft-consensus-state-machine.readthedocs.io/en/latest/?badge=latest)
[![License](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](https://opensource.org/licenses/Apache-2.0)

**Executive Overview:**
`raft-consensus-state-machine` is a high-performance, fault-tolerant consensus protocol implementation in C, designed to ensure the consistency of state among a cluster of nodes. This implementation uses the Raft algorithm, which is widely recognized for its simplicity and practicality in distributed systems.

**Problem Statement:**
In distributed systems, ensuring data consistency and fault tolerance is crucial. Traditional consensus algorithms like Paxos can be complex and difficult to implement. The Raft algorithm provides a simpler and more practical approach to distributed consensus. However, the original implementation in various programming languages may not fully meet the requirements of real-world enterprise applications, particularly in terms of performance and customizability.

## ASCII Architecture / Flow Diagram

```plaintext
+---------------------+
| Client              |
+---------------------+
          |
          v
+---------------------+
| Leader              |
|  - Voter            |
+---------------------+
          |  (Request)
          v
+---------------------+
| Follower            |
+---------------------+
          |  (AppendEntries)
          v
+---------------------+
| State Machine       |
+---------------------+
          |
          v
+---------------------+
| Persistent Store    |
+---------------------+
```

## Algorithmic & Design Decisions

### Concurrency Model

- **Single-threaded Event Loop:** The implementation uses a single-threaded event loop to process all operations and messages. This approach simplifies concurrency management and ensures thread safety.
- **Non-blocking I/O:** Non-blocking I/O operations are used to handle network communication, which reduces the risk of blocking and improves overall performance.

### Data Structures

- **Configuration:** A configuration structure is used to store cluster information, including the list of nodes and their roles (leader, follower, or candidate).
- **Log Entry:** Each log entry contains a command to be executed by the state machine and a term number.
- **State Machine:** A generic state machine interface is provided to allow the application to define its specific state transitions and commands.
- **Persistent Store:** A persistent store is used to store log entries and leader information. This ensures that the system can recover from failures and maintain consistency.

### Trade-offs

- **Performance vs. Simplicity:** While the Raft algorithm is simpler to implement and understand, it may not be as performant as more complex algorithms. The single-threaded approach and non-blocking I/O are chosen to strike a balance between performance and simplicity.
- **State Machine Customization:** The state machine interface is designed to be flexible, allowing different applications to define their own behavior. However, this flexibility comes at the cost of additional complexity in the implementation.

## Installation, Build Instructions & CLI Command Recipes

### Prerequisites

- **CMake:** Ensure CMake is installed on your system.
- **C Compiler:** A C compiler like GCC or Clang.
- **Development Libraries:** Ensure you have the necessary development libraries installed.

### Build Instructions

1. Clone the repository:
   ```sh
   git clone https://github.com/AlibabaCloud-DevOps/raft-consensus-state-machine.git
   cd raft-consensus-state-machine
   ```

2. Create a build directory and configure the build:
   ```sh
   mkdir build
   cd build
   cmake ..
   ```

3. Build the project:
   ```sh
   make
   ```

### CLI Command Recipes

To start the leader node:
```sh
./raft-consensus-state-machine --role leader --config config.json
```

To start a follower node:
```sh
./raft-consensus-state-machine --role follower --config config.json
```

### Example Configuration File

```json
{
  "node_id": "1",
  "nodes": [
    { "id": "1", "address": "127.0.0.1:23801" },
    { "id": "2", "address": "127.0.0.1:23802" },
    { "id": "3", "address": "127.0.0.1:23803" }
  ]
}
```

## Test Coverage & Benchmark Results

### Test Coverage

Test coverage is provided to ensure the reliability and correctness of the implementation. You can run the tests using the following command:

```sh
make test
```

### Benchmark Results

To run the benchmarks, use the following command:

```sh
./benchmark --nodes 3 --log_level debug
```

This will run the benchmark with 3 nodes and log detailed information for debugging purposes.

For more detailed results, refer to the `benchmark` directory where the results will be saved.

---

This README provides a comprehensive overview of the `raft-consensus-state-machine` project, including its architecture, implementation details, and usage instructions.