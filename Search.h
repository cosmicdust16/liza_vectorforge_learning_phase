#pragma once
#include <vector>
#include <string>
#include "Store.h"
#include "DistanceMetric.h"
using namespace std;

struct searchResult{
    string id;
    double score;
};

class Search{
    public:
        vector<searchResult> topK(const Store& store, const DistanceMetric& metric, const vector<double>& query
        , size_t k) const;

};