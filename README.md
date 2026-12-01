# liza_vectorforge_learning_phase
# Mini-VectorForge
The engine stores vectors, supports multiple distance metrics, lets you search for the closest matches, and can recover its state from an append-only log file.

- insert and update vectors using ID
- delete vectors
- search for top-k closest vectors
- distance metrics:
  - L2 
  - cosine
  - dot product
- event logging for insertion and deletion
- recovery from the log
- CLI
- tests

## Project structure

- `Store` - manages vectors in memory
- `DistanceMetric` - abstract interface for distance calculations
- `L2Distance`, `Cosine`, `DotProduct` - metric implementations
- `Search` - top-k search logic
- `EventLog` - logging and recovery
- `VectorEngine` - ties everything together
- `main.cpp` - CLI
- `tests.cpp` - test cases

## Build

### CLI

```
g++ Store.cpp DistanceMetric.cpp Search.cpp EventLog.cpp VectorEngine.cpp main.cpp -o vectorforge
```

### Tests

```
g++ Store.cpp DistanceMetric.cpp Search.cpp EventLog.cpp VectorEngine.cpp tests.cpp -o tests
```

## Run CLI

```
./vectorforge
```

commands for CLI:

```
INSERT <id> <v1> <v2> ... <vn>
DELETE <id>
SEARCH <k> <q1> <q2> ... <qn>
RECOVER
QUIT
```

## Run tests

```
./tests
```

if the tests pass, "All tests passed" must be printed

## Progress

- [x] Created the starter project
- [x] Build vector storage
- [x] Add distance formulas
- [x] Add search
- [x] Add logging and recovery
- [x] Add CLI
- [x] Add tests