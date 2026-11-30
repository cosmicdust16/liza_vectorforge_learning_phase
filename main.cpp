#include <iostream>
#include "Store.h"
#include "DistanceMetric.h"
using namespace std;
void printVector(const vector<double>& values) {
    for (double value : values) {
        cout << value << " ";
    }

    cout << endl;
}

int main() {
    L2Distance l2;
    Cosine cosine;
    DotProduct dot;
    vector<double> first = {1.0, 2.0};
    vector<double> second = {4.0, 6.0};
    cout << "L2 " << l2.calculate(first, second)<< endl;
    cout << "Cosine "<< cosine.calculate({1.0, 0.0}, {0.0, 1.0})<< endl;
    cout << "Dot "<< dot.calculate({1.0, 2.0}, {3.0, 4.0})<< endl;
    //error
    l2.calculate({1.0, 2.0}, {1.0, 2.0, 3.0});


}