#include <iostream>
#include <vector>

#include "DistanceMetric.h"
#include "VectorEngine.h"

using namespace std;

void printResults(const vector<searchResult>& results) {
    for (const searchResult& result : results) {
        cout << result.id
             << " | score: "
             << result.score
             << endl;
    }
}

int main() {
    L2Distance l2;

    vector<searchResult> resultsBeforeRestart;

    // First engine: insert five vectors and delete two.
    {
        VectorEngine engine(3, l2, "engine_demo.log");

        engine.insert("apple", {1.0, 2.0, 3.0});
        engine.insert("banana", {2.0, 3.0, 4.0});
        engine.insert("cherry", {3.0, 4.0, 5.0});
        engine.insert("date", {4.0, 5.0, 6.0});
        engine.insert("elderberry", {5.0, 6.0, 7.0});

        engine.erase("banana");
        engine.erase("date");

        cout << "Vectors before restart: "
             << engine.size()
             << endl;

        resultsBeforeRestart = engine.searchTopK({1.0, 2.0, 3.0}, 3);

        cout << "\nSearch before restart:" << endl;
        printResults(resultsBeforeRestart);
    }

    // The first engine is now destroyed. Its log file closes.
    VectorEngine recoveredEngine(3, l2, "engine_demo.log");

    if (!recoveredEngine.recover()) {
        cout << "Recovery failed." << endl;
        return 1;
    }

    cout << "\nVectors after recovery: "
         << recoveredEngine.size()
         << endl;

    vector<searchResult> resultsAfterRecovery =
        recoveredEngine.searchTopK({1.0, 2.0, 3.0}, 3);

    cout << "\nSearch after recovery:" << endl;
    printResults(resultsAfterRecovery);

    return 0;
}