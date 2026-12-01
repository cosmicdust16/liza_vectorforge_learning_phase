#include <iostream>
#include <vector>
#include "EventLog.h"
#include "Store.h"

using namespace std;

void printVector(const vector<double>& values) {
    for (double value : values) {
        cout << value << " ";
    }

    cout << endl;
}

int main() {
    // First program session: write operations into the log.
    {
        EventLog log("recovery_demo.log");

        log.appendInsert("apple", {1.0, 2.0, 3.0});
        log.appendInsert("banana", {4.0, 5.0, 6.0});
        log.appendInsert("cherry", {7.0, 8.0, 9.0});
        log.appendInsert("date", {10.0, 11.0, 12.0});
        log.appendInsert("elderberry", {13.0, 14.0, 15.0});

        log.appendDelete("banana");
        log.appendDelete("date");

        cout << "Log records written." << endl;
    }

    // The first EventLog object is destroyed here.
    // Its file closes automatically.

    // Second program session: start with an empty Store and recover it.
    Store recoveredStore(3);
    EventLog recoveryLog("recovery_demo.log");

    if (recoveryLog.recover(recoveredStore)) {
        cout << "Recovery succeeded." << endl;
    } else {
        cout << "Recovery failed." << endl;
        return 1;
    }

    cout << "Recovered vector count: "
         << recoveredStore.size()
         << endl;

    vector<double> result;

    if (recoveredStore.getVector("apple", result)) {
        cout << "Apple: ";
        printVector(result);
    }

    if (!recoveredStore.getVector("banana", result)) {
        cout << "Banana was deleted correctly." << endl;
    }

    if (!recoveredStore.getVector("date", result)) {
        cout << "Date was deleted correctly." << endl;
    }

    if (recoveredStore.getVector("elderberry", result)) {
        cout << "Elderberry: ";
        printVector(result);
    }

    return 0;
}