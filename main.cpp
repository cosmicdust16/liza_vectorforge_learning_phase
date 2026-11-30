#include <iostream>
#include "Store.h"
#include "DistanceMetric.h"
#include "Search.h"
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
    Store store(2);

    store.insertUpdate("A", {0.0, 0.0});
    store.insertUpdate("B", {1.0, 1.0});
    store.insertUpdate("C", {2.0, 2.0});
    store.insertUpdate("D", {3.0, 3.0});
    store.insertUpdate("E", {4.0, 4.0});

    L2Distance l2;
    Search search;

    vector<double> query = {1.0, 1.0};

    cout << "Top 3 closest vectors to [1, 1]:" << endl;

    vector<searchResult> results =
        search.topK(store, l2, query, 3);

    printResults(results);

    cout << endl;
    cout << "Search with k = 0:" << endl;

    vector<searchResult> emptyResults =
        search.topK(store, l2, query, 0);

    cout << "Result count: "
         << emptyResults.size()
         << endl;

    return 0;
}