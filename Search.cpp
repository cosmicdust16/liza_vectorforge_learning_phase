#include "Search.h"
#include <algorithm>
vector<searchResult> Search::topK(const Store& store, const DistanceMetric& metric, const vector<double>& query, 
    size_t k) const{
        //Reject a query with the wrong dimension.
        if(query.size()!= store.getDimension())
            throw invalid_argument("query has wrong dimension");
        //Return an empty result if k is 0.
        if(k==0)
            return {};
        vector<searchResult> results;
        const unordered_map<string, vector<double>>& allVec = store.getAllVectors();//const & version 
        //only reads the existing map, instead of copying the entire thing again
        
        //Loop through store.getAllVectors().
        //Calculate each vector’s score.
        //Add each ID and score to a vector<SearchResult>.
        for(const auto& x:allVec){
            struct searchResult s;
            s.score =  metric.calculate(query, x.second);
            s.id = x.first;
            results.push_back(s);
        }
        //Sort scores from smallest to largest.
        sort(results.begin(),results.end(), [](const searchResult& first, const searchResult& second)
        {if (first.score == second.score) {
            return first.id < second.id;
            }
        return first.score < second.score;});
        //Return only the first k, or all results when k is larger than the number stored.
        if(results.size()>k){
            results.resize(k);
        }
        return results;
 }