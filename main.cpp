#include <iostream>
#include "Store.h"
using namespace std;
int main(){
    cout<<"Mini VectorForge project started"<<endl;
    Store s(2);
    s.insertUpdate("a", {1,2});
    cout<< s.size();
    s.insertUpdate("b", {9,2});
    cout<< s.size();
    s.insertUpdate("c", {1,7});
    cout<< s.size();
    s.erase("a");
    cout<< s.size();
}