#include "Store.h"
using namespace std;
//constructor
Store::Store(size_t dimension1){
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

size_t Store::size(){
    return vectors.size();
}

bool Store::erase(const string& id){
    vectors.erase(id);
}