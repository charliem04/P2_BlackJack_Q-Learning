//
// Created by charl on 10/16/2024.
//

#ifndef STRATEGY_H
#define STRATEGY_H

#include <vector>
#include <cmath>

class Strategy {
public:
    double epsilon;
    double alpha;
    double gamma;

    std::vector<std::vector<std::vector<double>>> QValsNoAce, QValsWithAce;

    Strategy();

    int decide(int dealerShow, int playerHas, bool usableAce);

    void updateQVals(int dealerShow, int playerHad, int action, double r, int playerHas, bool hadUsableAce, bool hasUsableAce);

};

#endif //STRATEGY_H
