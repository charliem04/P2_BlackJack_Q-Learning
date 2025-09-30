//
// Created by charl on 10/16/2024.
//

#include "Blackjack.h"

/// The default constructor for the Blackjack class.
///
/// This constructor initializes the two class vector members, playerHand and dealerHand,
/// which will represent the cards in the player’s and dealer’s hands, respectively. No
/// cards should be drawn or dealt in the constructor.
Blackjack::Blackjack() : dealerHand(0), playerHand(0) {

}

/// This function is responsible for initializing a new round of Blackjack, dealing
/// two cards to both the player and the dealer using the drawCard() function. The value of the dealer’s
/// cards are not evaluated until the endRound function described below, so this simplification does not
/// allow for the dealer to win by natural blackjack until after the user has had a turn to draw cards.
void Blackjack::startRound() {

    dealerHand.push_back(drawCard());
    dealerHand.push_back(drawCard());

    playerHand.push_back(drawCard());
    playerHand.push_back(drawCard());

}

/// This function simulates drawing a random card from the deck. Use the rand()
/// function to generate a random integer between 1 and 10, inclusive.
int Blackjack::drawCard() {
    const int randomCard = (rand() % 10) + 1;

    return randomCard;

}

/// This function checks if the player’s hand contains
/// a usable Ace, meaning an Ace that can be counted as 11 without the total hand value exceeding 21.
///
/// To determine this, iterate through the cards in the hand to check for an Ace (represented by the value
/// 1). If the total hand value plus 10 (to account for the Ace being counted as 11) is less than or equal
/// to 21, return true, indicating that the Ace can be used as 11. Otherwise, return false.
///
/// @param hand a passed vector representing an active hand in a blackjack object.
///
/// @return bool val representing whether an ace in the hand is usable (true), otherwise (false).

bool Blackjack::hasUsableAce(std::vector<int>& hand) {

    bool hasAce = false;
    int total = 0;

    for (int i : hand) { // look through hand

        total += hand[i]; // add up cards

        if (hand[i] == 1) { // if one card is ace
            hasAce = true; // update
        }
    }

    if (hasAce) { // if ace is true

        total = total + 10; // make it 11

    }

    if (total <= 21) { // if hand doesnt bust
        return true; // ace is usable
    }

    return false; // otherwise not usable
}

/// This function calculates the total value of the
/// player’s hand with all Aces counted as 1. The hand is represented as a vector of integers, and this
/// function adds up all the card values directly without special handling for Aces. Use this function when
/// determining the minimum value of the hand, where necessary.
///
/// @param hand a passed vector representing an active hand in a blackjack object.
///
/// @return an int val representing the minimum total of the passed hand.

int Blackjack::getMinHandValue(std::vector<int>& hand) {

    int total = 0;

    for (int i = 0; i < hand.size(); i++) {
        total += hand[i];
    }

    return total;

}

/// This function calculates the maximum value of
/// the player’s hand by counting Aces as 11 where possible. The function should first compute the
/// minimum value of the hand then add 10 to the total if the hand contains an Ace and adding 10
/// would not cause the hand to bust (i.e., exceed 21). This function can be used to determine the best
/// possible hand value for the player without exceeding 21.
///
/// @param hand a passed vector representing an active hand in a blackjack object.
///
/// @return an int val representing the maximum total of the passed hand if the hand contains a usable ace,
/// otherwise returns the minimum total.

int Blackjack::getMaxHandValue(std::vector<int>& hand) {

    int total = 0;

    for (int i = 0; i < hand.size(); i++) {
        total += hand[i];
    }

    if (hasUsableAce(hand)) {
        int fullAceTotal = total + 10;

        return fullAceTotal;
    }

    return total;

}

/// This function determines the outcome of the round. It compares the player’s hand
/// value with the dealer’s and decides whether the player has
/// The player’s loss due to busting should be checked before proceeding with the dealer’s actions and hand
/// comparisons;
///
/// similarly, the player’s win due to the dealer busting should be checked before comparing
/// hands.
///
/// Once a final result is known, skip any remaining card draws or checks.
///
/// After determining the result to return, this function should also clear() both the player’s and dealer’s hand vectors
/// to prepare for the next round; this vector function empties the contents of the container, setting its size() to 0.
///
/// @return an int val representing whether the player has won (return 1), lost (return-1), or tied (return 0).

int Blackjack::endRound() {

    // the player has won (return 1), lost (return-1), or tied (return 0).

    // get dealer and players active value

    int activePlayerValue = 0;

    int playerMin = getMinHandValue(playerHand);
    int playerMax = getMaxHandValue(playerHand);

    if ( playerMax <= 21) {

        activePlayerValue = playerMax;

    } else {

        activePlayerValue = playerMin;

    }

    // The rules are as follows:

    // – If the player’s hand minimum value exceeds 21, the player automatically loses.

    // The player’s loss due to busting should be checked before proceeding with the dealer’s actions and hand
    // comparisons;

    if ( activePlayerValue > 21 ) {

        playerHand.clear();
        dealerHand.clear();

        return -1; // player bust (player loss)

    }


    // – The dealer always hits until their hand reaches at least 17, and they must hit on any soft 17 (a 17 that includes an Ace being used as 11).

    int activeDealerValue = 0;

    int dealerMin = getMinHandValue(dealerHand);
    int dealerMax = getMaxHandValue(dealerHand);

    if (dealerMax <= 21) {

        activeDealerValue = dealerMax;

    } else {

        activeDealerValue = dealerMin;

    }

    while ( activeDealerValue < 17 || activeDealerValue == 17 && hasUsableAce(dealerHand)) {

        dealerHand.push_back(drawCard());

        dealerMin = getMinHandValue(dealerHand);
        dealerMax = getMaxHandValue(dealerHand);

        if (dealerMax <= 21) {

            activeDealerValue = dealerMax;

        } else {

            activeDealerValue = dealerMin;

        }
    }

    // – If the dealer busts (i.e., their hand’s minimum value exceeds 21), the player automatically wins.

    if ( activeDealerValue > 21) {

        playerHand.clear();
        dealerHand.clear();

        return 1; // dealer bust (player win)

    }

    // – If the player’s hand is higher than the dealer’s but less than or equal to 21, the player wins.

    if (activePlayerValue > activeDealerValue) {

        playerHand.clear();
        dealerHand.clear();

        return 1; // player wins by count

    }

    // similarly, the player’s win due to the dealer busting should be checked before comparing
    // hands.

    // – If the dealer’s hand is higher than the player’s but less than or equal to 21, the player loses.

    if (activePlayerValue < activeDealerValue) {

        playerHand.clear();
        dealerHand.clear();

        return -1; // player loses by count

    }

    // – If the hands are equal, the result is a tie.

    if (activePlayerValue == activeDealerValue) {

        playerHand.clear();
        dealerHand.clear();

        return 0; // player ties the dealer

    }

    return 0; // dummy return; shouldn't be reached
}
