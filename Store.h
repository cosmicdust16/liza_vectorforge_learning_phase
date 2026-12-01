//owns vectors in memory and enforces one fixed dimension
#pragma once
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;
class Store{
    private: 
        size_t dimension;
        unordered_map<string, vector<double>> vectors;
    public:
        Store(size_t dimension);
        bool insertUpdate(const string& id, const vector<double>& values);
        bool erase(const string& id);
        size_t size() const; //const makes it a read onnly function
        bool getVector(const string& id, vector<double>& result) const;
        const unordered_map<string, vector<double>>& getAllVectors() const;//lets the future search code visit every stored ID and vector.
        size_t getDimension() const;//lets the future search code validate the query vector
        void clear();
        bool contains(const string& id);
};