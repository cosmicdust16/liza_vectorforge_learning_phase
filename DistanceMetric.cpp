#include "DistanceMetric.h"
#include <cmath>
using namespace std;
double L2Distance::calculate(const vector<double>& first, const vector<double>& second) const {
    if (first.size() != second.size()) {
        throw invalid_argument("Vectors must have the same dimension");
    }
    double total = 0.0;
    for (size_t i = 0; i < first.size(); i++) {
        double difference = first[i] - second[i];
        total = total + (difference * difference);
    }
    return sqrt(total);
}

string L2Distance::name() const {
    return "l2";
}

double DotProduct::calculate(const vector<double>& first, const vector<double>& second) const {
    if (first.size() != second.size()) {
        throw invalid_argument("Vectors must have the same dimension");
    }
    double dotProduct = 0.0;
    for (size_t i = 0; i < first.size(); i++) {
        dotProduct = dotProduct + (first[i] * second[i]);
    }
    //negating as higher dot product means more similarity and we need the opposite
    return -dotProduct;
}

string DotProduct::name() const {
    return "dot";
}

double Cosine::calculate(const vector<double>& first, const vector<double>& second) const {
    if (first.size() != second.size()) {
        throw invalid_argument("Vectors must have the same dimension");
    }
    double dotProduct = 0.0;
    double l1= 0.0;
    double l2 = 0.0;

    for (size_t i = 0; i < first.size(); i++) {
        dotProduct = dotProduct + (first[i] * second[i]);
        l1+= (first[i] * first[i]);
        l2+= (second[i] * second[i]);
    }

    l1 = sqrt(l1);
    l2 = sqrt(l2);

    if (l1 == 0.0 || l2 == 0.0) {
        throw invalid_argument("zero vector is not allowed");
    }

    double cosineSimilarity = dotProduct / (l1 *l2);
    return 1.0 - cosineSimilarity; //as we want smaller score to represent a closer match
}

string Cosine::name() const {
    return "cosine";
}
