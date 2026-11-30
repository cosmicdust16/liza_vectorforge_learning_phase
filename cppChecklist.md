# CPP Checklist

1. **const** keyword - A const reference lets a function read an object without copying it or changing it. pass as const data_type& name

2. vec.size() returns data type size_t. it is explicitly used for size

3. **File streams**  - three types
    - ofstream: writes to a file.
    - ifstream: reads from a file.
    - fstream: can both read and write.

writing
```
#include < fstream >
ofstream log("vectors.log", ios::app);
    log << "1 ADD oak 0.2 0.7\n"; - write to the file
    log.flush(); - sends bufffered output to the file
```
reading
```
ifstream input("vectors.log");
string line;
while (getline(input, line))
    cout << line << '\n';
```

4. distance metrics
    - dot product - check for equal size of vector and then calculate their dot product\
        a higher value means more similarity
    - L2 distance - straight line distance between two vectors. add squared differences and return the squareroot\
        a lower value means more similarity
    - cosine similarity - dot product divided by the lengths of both vectors\
        Similarity is larger-is-better. To turn it into a distance where smaller is better, use 1.0 - similarity

5. sorting a vector of pairs in descending order by the second value - use a custom comparator
    ```
    sort(results.begin(), results.end(), [](const auto& left, const auto& right) {
        return left.second > right.second;});
    ```

6. CLI - command line interface
getting input from cli and parsing it -
```
#include <sstream>
string line;
    getline(cin, line);

    istringstream command(line);
    string operation;
    string id;

    if (!(command >> operation >> id)) {
        cerr << "Expected a command and ID\n";
        return 1;
    }
```
istringstream command(line); makes a stream from that string, so >> can extract whitespace-separated fields.\
string operation; and string id; create places for the first and second fields.
