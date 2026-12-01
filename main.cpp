#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <exception>
#include "DistanceMetric.h"
#include "VectorEngine.h"

using namespace std;

bool readValues(istringstream& input, vector<double>& values){
    double value;

    while(input>>value){
        values.push_back(value);
    }

    return input.eof();//returns true if a read operation has attempted to read past the end of a file or stream
}

void printResults(const vector<searchResult>& results){
    if(results.empty()){
        cout<<"No matching vectors"<<endl;
        return;
    }
    for(const searchResult& result: results){
        cout<< result.id<< " score = "<< result.score<<endl;
    }
}

int main(){
    //taking dimension as input
    size_t dimension =0;
    while(dimension==0){
        int dimint;
        cout<<"Enter vector dimension: ";
        cin>>dimint;
        if(dimint<=0)
            cout<<"Dimension must be greater than 0."<<endl;
        else
            dimension = static_cast<size_t>(dimint);
    }
    cin.ignore(); //ignores the newline character left by cin, so that getline used later doesn't create a problem

    //taking metric as an input
    L2Distance l2;
    DotProduct dot;
    Cosine cosine;
    DistanceMetric* metric;
    while(true){
        cout<<"Enter the distance metric you want to use (l2, dot, cosine): ";
        string mIn;
        getline(cin, mIn);
        if(mIn=="l2"){
            metric = &l2;
            break;
        }
        else if(mIn =="dot"){
            metric = &dot;
            break;
        }
        else if(mIn =="cosine"){
            metric = &cosine;
            break;
        }
        else
            cout<<"Wrong metric entered"<<endl;
    }

    //create the engine
    VectorEngine engine(dimension, *metric, "vectorforge.log");

    cout << "\nCommands:" << endl;
    cout << "INSERT <id> <v1> <v2> ..." << endl;
    cout << "DELETE <id>" << endl;
    cout << "SEARCH <k> <q1> <q2> ..." << endl;
    cout << "RECOVER" << endl;
    cout << "QUIT" << endl;

    string line;
    while(true){
        getline(cin, line);
        istringstream commandReader(line);
        string command;
        commandReader>>command;
        if(command=="INSERT"){
            string id;
            vector<double> values;
            if(!(commandReader>>id) || !readValues(commandReader, values)){
                cout<<"Usage: INSERT <id> <v1> <v2> ..." << endl;
                continue;
            }
            if(engine.insert(id,values))
                cout<<"Vector inserted/updated"<<endl;
            else
                cout << "Insert failed. Check ID and vector dimension"<<endl;
        }
        else if(command =="DELETE"){
            string id;
            if(!(commandReader>>id)) {
                cout << "Usage: DELETE <id>" << endl;
                continue;
            }

            if (engine.erase(id))
                cout << "Vector deleted." << endl;
            else
                cout << "Delete failed. ID may not exist." << endl;
        }
        else if(command =="SEARCH"){
            int k;
            vector<double> query;
            if(!(commandReader>>k) || k<0 || !readValues(commandReader, query)) {
                cout << "Usage: SEARCH <k> <q1> <q2> ..."  << endl;
                continue;
            }
            try {
                vector<searchResult> results = engine.searchTopK(query, k);
                printResults(results);
            }
            catch (const exception& error) {
                cout << "Search failed: "<< error.what()<< endl;
            }
        }
        else if(command =="RECOVER"){
            if (engine.recover()) {
                cout << "Recovery completed. Vectors loaded: "<< engine.size() << endl;
            } 
            else
                cout << "Recovery failed." << endl;
        }
        else if (command == "QUIT") {
            break;
        }
        else if (command.empty()) {
            continue;
        }
        else {
            cout << "Unknown command." << endl;
        }
    }
}