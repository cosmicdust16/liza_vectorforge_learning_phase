#include "EventLog.h"
#include <stdexcept>
#include <sstream>
using namespace std;

//constructor
EventLog::EventLog(const string& logFileName):fileName(logFileName), nextSeq(1){
    //read existing records to find the next sequence number
    ifstream inputFile(fileName); //reads existing log lines
    size_t prevSeq;
    string unusedRestOfLine;
    
    while(inputFile>>prevSeq){  //>> reads the file word by word, getline reads line by line, for char by char, file.get(ch)
        if(prevSeq>=nextSeq)
            nextSeq=prevSeq+1;
        getline(inputFile, unusedRestOfLine);
        //getline reads and discards the rest of that one line. This moves the file cursor to the start of the next log record
    }
    logFile.open(fileName, ios::app);
    if (!logFile.is_open()) {
            throw runtime_error("Could not open log file");
    }
}
//insertion
bool EventLog::appendInsert(const string& id, const vector<double>& values){
    if(!logFile.is_open())
        return false;
    logFile<<nextSeq<<" INSERT "<<id;
    for(double value: values){
        logFile<<" "<< value;
    }
    logFile<<'\n';
    logFile.flush();
    //Forces C++ to write buffered data to the file immediately. bcz the assignment asks to update log before store
    if(!logFile) //checks if flush failed
        return false;
    nextSeq++;
    return true;
}
//deletion
bool EventLog::appendDelete(const string&id){
    if(!logFile.is_open())
        return false;
    logFile<<nextSeq<<" DELETE "<<id<< '\n';
    logFile.flush();
    if(!logFile) 
        return false;
    nextSeq++;
    return true;
}
//recover
bool EventLog::recover(Store& store){
    logFile.flush();
    ifstream inputFile(fileName);//Creates a file input stream to read the saved log file.
    //ifstream means input file stream.
    //fileName is the log-file name saved in the constructor.
    if (!inputFile.is_open())
        return false;
    store.clear();
    string line;
    size_t prevSeq;
    size_t seq;
    bool firstRecord = true;
    while(getline(inputFile, line)){
        if(line.empty())
            continue;//skips blank lines
        
        istringstream lineReader(line); //Turns the text from one line into something C++ can read word by word.
        string command;
        string id;
        if(!(lineReader>>seq>>command>>id))
            return false;
        if (!firstRecord && seq<= prevSeq)//Checks that sequence numbers increase
            return false;
        prevSeq = seq;
        firstRecord = false;
        if(command == "INSERT"){
            vector<double> values;
            double value;
            while(lineReader>>value){
                values.push_back(value);
            }
            if(!store.insertUpdate(id,values))
                return false; //dont use appendInsert as we don't want to change log
        }
        else if(command == "DELETE"){
            store.erase(id);
        }
        else
            return false;

    }
    return true;
}