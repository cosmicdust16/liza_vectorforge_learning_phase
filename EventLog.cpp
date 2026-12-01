#include "EventLog.h"
#include <stdexcept>
using namespace std;

//constructor
EventLog::EventLog(const string& logFileName):fileName(logFileName), nextSeq(1){
    //read existing records to find the next sequence number
    ifstream inputFile(fileName); //reads existing log lines
    size_t prevSeq;
    string unusedRestOfLine;
    while(inputFile>>prevSeq){  //>> reads the file word by word, getline reads line by line, for char by char, file.get(ch)
        if(prevSeq>=nextSeq)
            nextSeq+=1;
        getline(inputFile, unusedRestOfLine);
        //getline reads and discards the rest of that one line. This moves the file cursor to the start of the next log record
        
        // open the same file in append mode for adding new records.
        logFile.open(fileName, ios::app);
        if (!logFile.is_open()) {
            throw runtime_error("Could not open log file");
        }
    }
}

