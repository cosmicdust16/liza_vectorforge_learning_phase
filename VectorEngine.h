#pragma once
#include "EventLog.h"
#include "DistanceMetric.h"
#include "Search.h"
#include "Store.h"
using namespace std;
//prevents the CLI from directly changing Store without first writing to EventLog
class VectorEngine{
    private:
        Store store;
        const DistanceMetric& metric;
        Search searcher;
        EventLog eventLog;
    public:
        VectorEngine(size_t dimension, const DistanceMetric& selectedMetric, const string& logFileName);
        size_t size()const;
        bool insert(const string& id, const vector<double>& values);
        bool erase(const string& id);
        vector<searchResult> searchTopK(const vector<double>& query, size_t k)const;
        bool recover();

};