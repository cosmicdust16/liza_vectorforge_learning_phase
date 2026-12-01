#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "DistanceMetric.h"
#include "Search.h"
#include "Store.h"
#include "VectorEngine.h"

using namespace std;

bool almostEqual(double first, double second) {
    return abs(first - second) < 0.000001;
}

void assertSameResults(const vector<searchResult>& first, const vector<searchResult>& second) {
    assert(first.size() == second.size());
    for (size_t i = 0; i < first.size(); i++) {
        assert(first[i].id == second[i].id);
        assert(almostEqual(first[i].score, second[i].score));
    }
}

void testDistanceMetrics() {
    L2Distance l2;
    Cosine cosine;
    DotProduct dot;
    assert(almostEqual(l2.calculate({1.0, 2.0}, {4.0, 6.0}),5.0));
    assert(almostEqual(cosine.calculate({1.0, 0.0}, {0.0, 1.0}),1.0));
    assert(almostEqual(dot.calculate({1.0, 2.0}, {3.0, 4.0}), -11.0));
}

void testTopKSearch() {
    Store store(2);
    L2Distance l2;
    Search search;
    for (int i = 0; i <= 20; i++) {
        string id = "v" + to_string(i);
        assert(store.insertUpdate(id,{static_cast<double>(i), 0.0}));
    }
    vector<searchResult> top3 = search.topK(store, l2, {0.0, 0.0}, 3);
    assert(top3.size() == 3);
    assert(top3[0].id == "v0");
    assert(top3[1].id == "v1");
    assert(top3[2].id == "v2");

    vector<searchResult> top5 = search.topK(store, l2, {0.0, 0.0}, 5);

    assert(top5.size() == 5);
    assert(top5[0].id == "v0");
    assert(top5[1].id == "v1");
    assert(top5[2].id == "v2");
    assert(top5[3].id == "v3");
    assert(top5[4].id == "v4");
}

void testUpdateAndDelete() {
    Store store(2);
    L2Distance l2;
    Search search;
    //testing updation
    assert(store.insertUpdate("apple", {10.0, 0.0}));
    assert(store.insertUpdate("apple", {1.0, 0.0}));
    vector<double> appleValues;
    assert(store.getVector("apple", appleValues));
    assert(appleValues.size() == 2);
    assert(almostEqual(appleValues[0], 1.0));
    assert(almostEqual(appleValues[1], 0.0));


    vector<searchResult> beforeDelete = search.topK(store, l2, {0.0, 0.0}, 1);
    assert(beforeDelete.size() == 1);
    assert(beforeDelete[0].id == "apple");
    assert(almostEqual(beforeDelete[0].score, 1.0));

    //deletion
    assert(store.erase("apple"));
    vector<searchResult> afterDelete =search.topK(store, l2, {0.0, 0.0}, 1);
    assert(afterDelete.empty());
}

void testEdgeCases() {
    const string logName = "edge_case_test.log";
    remove(logName.c_str());
    L2Distance l2;
    {
        VectorEngine engine(2, l2, logName);
        // Searching an empty engine.
        vector<searchResult> emptySearch =
            engine.searchTopK({0.0, 0.0}, 5);

        assert(emptySearch.empty());

        // Deleting an ID that does not exist.
        assert(!engine.erase("missing"));

        // Wrong insert dimension.
        assert(!engine.insert("wrong-size", {1.0, 2.0, 3.0}));

        assert(engine.insert("one", {1.0, 0.0}));
        assert(engine.insert("two", {2.0, 0.0}));

        // k = 0.
        vector<searchResult> zeroK =
            engine.searchTopK({0.0, 0.0}, 0);

        assert(zeroK.empty());

        // k larger than stored vector count.
        vector<searchResult> largeK =
            engine.searchTopK({0.0, 0.0}, 10);

        assert(largeK.size() == 2);

        // Wrong query dimension must throw an error.
        bool threwError = false;

        try {
            engine.searchTopK({0.0}, 1);
        }
        catch (const invalid_argument&) {
            threwError = true;
        }

        assert(threwError);
    }

    remove(logName.c_str());
}

void testRecovery() {
    const string logName = "recovery_test.log";

    remove(logName.c_str());

    L2Distance l2;
    vector<searchResult> resultsBeforeRestart;

    // First engine session.
    {
        VectorEngine engine(2, l2, logName);

        assert(engine.insert("a", {0.0, 0.0}));
        assert(engine.insert("b", {1.0, 0.0}));
        assert(engine.insert("c", {2.0, 0.0}));
        assert(engine.insert("d", {3.0, 0.0}));
        assert(engine.insert("e", {4.0, 0.0}));

        assert(engine.erase("b"));
        assert(engine.erase("d"));

        assert(engine.size() == 3);

        resultsBeforeRestart =
            engine.searchTopK({0.0, 0.0}, 3);
    }

    // First engine is destroyed. A new engine reads the same log.
    {
        VectorEngine recoveredEngine(2, l2, logName);

        assert(recoveredEngine.recover());
        assert(recoveredEngine.size() == 3);

        vector<searchResult> resultsAfterRestart =
            recoveredEngine.searchTopK({0.0, 0.0}, 3);

        assertSameResults(
            resultsBeforeRestart,
            resultsAfterRestart
        );
    }

    remove(logName.c_str());
}

int main() {
    testDistanceMetrics();
    testTopKSearch();
    testUpdateAndDelete();
    testEdgeCases();
    testRecovery();
    cout << "All tests passed." << endl;
    return 0;
}