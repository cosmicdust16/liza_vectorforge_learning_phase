# liza_vectorforge_learning_phase
# Mini-VectorForge

A C++17 in-memory vector search engine built using OOP principles.

## Features

- Fixed-dimension vector storage
- Insert, update, and delete by ID
- Top-K nearest-neighbor search
- Multiple distance metrics:
  - L2 (Euclidean)
  - Cosine Distance
  - Dot Product Distance
- Append-only event logging
- Recovery from log replay
- Interactive CLI
- Automated test suite

## Architecture

| Component | Responsibility |
|------------|---------------|
| Store | Owns and manages vectors |
| DistanceMetric | Abstract distance interface |
| L2Distance / Cosine / DotProduct | Metric implementations |
| Search | Top-K search logic |
| EventLog | Persistent operation log |
| VectorEngine | Coordinates all components |
| CLI | User interaction layer |

## Build

### CLI

```bash
g++ -std=c++17 Store.cpp DistanceMetric.cpp Search.cpp EventLog.cpp VectorEngine.cpp main.cpp -o vectorforge
```

### Tests

```bash
g++ -std=c++17 Store.cpp DistanceMetric.cpp Search.cpp EventLog.cpp VectorEngine.cpp tests.cpp -o tests
```

## Run

```bash
./vectorforge
```

### Commands

```text
INSERT <id> <v1> <v2> ... <vn>
DELETE <id>
SEARCH <k> <q1> <q2> ... <qn>
RECOVER
QUIT
```

## Run Tests

```bash
./tests
```

Expected output:

```text
All tests passed.
```

## Progress

- [x] Created the starter project
- [x] Build vector storage
- [x] Add distance formulas
- [x] Add search
- [x] Add logging and recovery
- [x] Add CLI
- [x] Add tests