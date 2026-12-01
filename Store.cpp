#include "Store.h"
#include <stdexcept>
using namespace std;
//constructor
Store::Store(size_t dimension1){
    if (dimension1 == 0) {
        throw invalid_argument("dimension must be greater than zero");
    }
    dimension = dimension1;
}

bool Store::insertUpdate(const string& id, const vector<double>& values) {
    if (id.empty()) {
        return false;
    }
    if (values.empty()) {
        return false;
    }
    if (values.size() != dimension) {
        return false;
    }
    vectors[id] = values;
    return true;
}

size_t Store::size() const{
    return vectors.size();
}

bool Store::erase(const string& id){
    return vectors.erase(id)>0;
    //erase returns how many items it deleted: 1 if found, 0 if missing.
}

bool Store::getVector(const string& id, vector<double>& result) const{
    auto it = vectors.find(id);
    if(it == vectors.end())
        return false;
    else{
        result = it->second;
        return true;
    }
}

const unordered_map<string, vector<double>>& Store::getAllVectors() const{
    return vectors;
}

size_t Store::getDimension() const{
    return dimension;
}

void Store::clear(){
    vectors.clear();
}
bool Store::contains(const string& id){
    return vectors.find(id)!=vectors.end();
}