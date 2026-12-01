#include "VectorEngine.h"

VectorEngine::VectorEngine(size_t dimension, const DistanceMetric& selectedMetric, const string& logFileName)
: store(dimension),  eventLog(logFileName), metric(selectedMetric){
}

bool VectorEngine::insert(const string& id, const vector<double>& values){
    if(id.empty())
        return false;
    if(values.empty() || values.size()!=store.getDimension())
        return false;
    if(!eventLog.appendInsert(id, values))
        return false;
    return store.insertUpdate(id,values);
}
bool VectorEngine::erase(const string& id){
    if(id.empty())
        return false;
    if(!store.contains(id))
        return false;
    if(!eventLog.appendDelete(id))
        return false;
    return store.erase(id);
}
vector<searchResult> VectorEngine::searchTopK(const vector<double>& query, size_t k)const{
    return searcher.topK(store, metric, query, k);
}
bool VectorEngine::recover(){
    return eventLog.recover(store);
}
size_t VectorEngine::size() const {
    return store.size();
}