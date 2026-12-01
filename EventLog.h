#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "Store.h"
using namespace std;
class EventLog{
    private:
        ofstream logFile;
        string fileName;
        size_t nextSeq;
    public:
        EventLog(const string& logFileName);
        EventLog(const EventLog& other) = delete; 
        //this is a copy constructor, but = delete forbids it
        EventLog& operator=(const EventLog& other) = delete;
        //copy assignment operator, prevents assigning an event log to another 
        bool appendInsert(const string& id, const vector<double>& values);
        bool appendDelete(const string&id);
        bool recover(Store& store);

};