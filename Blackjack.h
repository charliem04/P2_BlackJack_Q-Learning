//
// Created by charl on 10/16/2024.
//

#ifndef BLACKJACK_H
#define BLACKJACK_H

#include <vector>
#include <cmath>

class Blackjack {
    public:

        std::vector<int> dealerHand;

        std::vector<int> playerHand;

        Blackjack();

        void startRound();

        static int drawCard();

        static bool hasUsableAce(std::vector<int>&);

        static int getMinHandValue(std::vector<int>&);

        static int getMaxHandValue(std::vector<int>&);

        int endRound();

};

#endif //BLACKJACK_H
