//
// Created by charl on 10/16/2024.
//

#include "Strategy.h"

//      The Strategy class is where you will implement Q-learning, a simple form of reinforcement learning.
// The goal of Q-learning is to allow the agent (the player) to learn which actions (Hit or Stay) lead to the
// best outcomes over many rounds of Blackjack. The agent does not know the rules of Blackjack upfront, so
// it learns through trial and error.

//      In reinforcement learning, the agent interacts with the environment (the game of Blackjack here) and
// takes actions in different situations (states). After taking an action, the agent receives feedback in the form of
// a reward. Based on this feedback, the agent updates its knowledge of which actions lead to better outcomes.
// Q-learning works by maintaining a table that stores the expected return (called the Q-value) for each
// possible combination of a state (e.g., the player’s hand and the dealer’s upcard) and an action (Hit or Stay).
// Over time, as the agent plays more rounds, it updates the Q-table to reflect what it has learned about which
// actions lead to better outcomes.

//      At each step, the agent faces a trade-off between exploring less frequently chosen actions to gather
// more information and exploiting what it has already learned to maximize its rewards. This balance will be
// managed using a technique called epsilon-greedy action selection.

//  Required Functions: You will implement the following functions to manage strategy learning and decision-making
//  through Q-learning:

/// Default constructor that initializes the Q-value tables and sets the exploration rate epsilon.
/// The Q-values should be initialized to 0.1 to encourage optimistic value estimation for learning.
/// Each object has epsilon set to 1.0, alpha set to 0.00005, gamma set to 0.99.
Strategy::Strategy() {
    epsilon = 1.0;
    alpha = 0.00005;
    gamma = 0.99;

    QValsNoAce.resize(11, std::vector<std::vector<double>>(22, std::vector<double>(2, 0.1)));

    QValsWithAce.resize(11, std::vector<std::vector<double>>(22, std::vector<double>(2, 0.1)));

    // Q-Value Tables: In this game, the agent needs to maintain two distinct Q-value tables:
    //      ˆ One table for states where the player has a usable Ace.
    //      ˆ One table for states where the player does not have a usable Ace.

    //  Each Q-value table is a 3D vector of doubles, where:
    //      ˆ The first dimension represents the dealer’s showing card (1 through 10).
    //      ˆ The second dimension represents the player’s hand value (2 through 21).
    //      ˆ The third dimension represents the two possible actions: index 0 for Stay and index 1 for Hit.
    //
    //  The Q-value tables will be initialized with small positive values of 0.1 at the start of training.
}

// Epsilon-Greedy Action Selection:

// In Q-learning, the agent must balance exploration (trying new actions to discover their rewards) with exploitation
// (choosing the best-known action based on the current Q-values). The epsilon-greedy strategy is used to achieve this balance.

//     Exploration:
//          With probability ϵ, the agent will choose a random action (either Hit or Stay), even
//          if it believes another action might be better. Since Blackjack only has two possible actions (Hit or
//          Stay), exploring randomly means selecting the opposite action to what would otherwise be chosen. If
//          the best-known action is to Stay, exploration means choosing Hit, and vice versa.

//     Exploitation:
//          With probability 1 − ϵ, the agent will choose the action with the highest Q-value for
//          the current state (dealer’s upcard and player’s hand value). This is known as exploitation, as the agent
//          is using its knowledge to maximize its expected reward.

// You will start with a high value of ϵ = 1.0, which means the agent will almost exclusively explore in the
// early stages of learning. As training progresses, ϵ’s value must decay over time so that the agent exploits
// more and explores less.

// Epsilon Decay Strategy:

//  To control how quickly the agent transitions from exploration to exploitation,we will decay ϵ gradually over time.
//  After every 100,000 rounds of Blackjack, update ϵ as follows:

//      epsilon ← max(0.0001, epsilon − 0.01)

//  This means that after each 100,000 rounds, ϵ decreases by 0.01, but it will never go below 0.0001. This
//  ensures the agent continues to explore occasionally, even after many rounds of training, while primarily
//  exploiting the best-known strategy.

// epsilonDecayConst = 0.01


///
/// This function implements action  selection following the epsilon-greedy rules.
///
///        Exploration:
///        If a randomly generated double in the range (0, 1] is less than ϵ, the agent explores by choosing the opposite
///        action to the one suggested by the highest Q-value in the appropriate table (Hit if Stay is preferred, and vice versa).
///
///        Exploitation:
///        Otherwise, the agent exploits its knowledge by selecting the action with the highest Q-value for the current state from the
///        appropriate table.
///
///        Aggressive Strategy:
///        If both actions have equal value estimates, select Hit for an aggressive strategy.
///        Return 1 for the agent hitting and 0 otherwise. The return will be used in the main program to
///        determine whether the agent draws another card or ends the round.
///
/// @param dealerShow int var representing dealers first card, used to find dealerIdx and nxtDealerIdx
/// @param playerHas int var representing  the current value of the player hand
/// @param usableAce bool var representing if the current player hand has a usable ace or not (true or false)
/// @return an int val representing Hit or Stand (1 or 0)
int Strategy::decide(int dealerShow, int playerHas, bool usableAce) { // decides the action of the player based off Q val tables

    std::vector<std::vector<std::vector<double>>> currentQTable = usableAce ? QValsWithAce : QValsNoAce;

    if (dealerShow < 1 || dealerShow > 10 || playerHas < 2 || playerHas > 21) {

        return 0; // Default to 'stay' or another safe action
    }

    double randomNumber = rand() / (double) RAND_MAX;

    int action;

    if (randomNumber < epsilon) {
        // Exploration: do opposite

        if (currentQTable[dealerShow-1][playerHas-2][0] == currentQTable[dealerShow-1][playerHas-2][1]) {
            action = 1;
        } else {
            action = currentQTable[dealerShow-1][playerHas-2][0] > currentQTable[dealerShow-1][playerHas-2][1] ? 1 : 0;
        }

        return action;

    } // Exploitation: do intended

    if (currentQTable[dealerShow-1][playerHas-2][0] == currentQTable[dealerShow-1][playerHas-2][1]) {
        action = 1;
    } else {
        action = currentQTable[dealerShow-1][playerHas-2][0] > currentQTable[dealerShow-1][playerHas-2][1] ? 0 : 1;
    }

    return action;
}

//  Q-learning Overview:
//
//      Q-learning works by updating the Q-value for a state-action pair based on the reward received and the
//      expected future rewards from the next state.
//
// The update rule is as follows:

//          Q(s,a) ← Q(s,a) + α(r + γ * max Q(s′,a′) − Q(s,a))
//                                       a′
//          Q(s,a) = current state
//          Q(s',a') = next state

//  Where:
//      ˆ Q(s,a) is the current Q-value for state s and action a,
//      ˆ α is the learning rate, controlling how much the agent updates its Q-values with new information,
//      ˆ r is the reward received after taking action a,
//      ˆ γ is the discount factor, controlling how much future rewards are valued relative to immediate rewards,
//      ˆ max_a′ * Q(s′,a′) is the maximum Q-value for the next state s′, over all possible actions a′.

//  Q-learning Parameters:
//      To ensure consistent results, you must use the following values for γ and α:

//          ˆ Discount Factor Gamma (γ): Use γ = 0.99, meaning the agent values future rewards almost as highly as immediate rewards.
//          ˆ Learning Rate Alpha (α): Use α = 0.00005, so that the agent learns cautiously over time.

///
///This function updates a Q-value in the appropriate table using the Q-learning update rules above. Be sure to
///use Q-values from the correct table for max_a′ Q(s′,a′) when updating non-terminal actions from the round.
///The logic of this function can be simplified by assuming player hand values over 21 are terminal, as this
///value signifies that the round cannot continue.
///
/// @param dealerShow int var representing dealers first card, used to find dealerIdx and nxtDealerIdx
/// @param playerHad int var representing  the current value of the player hand
/// @param action int var representing Hit or Stand (1 or 0)
/// @param r double var representing the current reward value
/// @param playerHas int var representing the new value of the player hand
/// @param hadUsableAce bool var representing if the current player hand has a usable ace or not (true or false)
/// @param hasUsableAce bool var representing if the new player hand has a usable ace or not (true or false)
///
void Strategy::updateQVals(int dealerShow, int playerHad, int action, double r, int playerHas, bool hadUsableAce, bool hasUsableAce) {

    std::vector<std::vector<std::vector<double>>> &currentQTable = hadUsableAce ? QValsWithAce : QValsNoAce;

    int dealerIdx = dealerShow - 1;
    int playerIdx = playerHad - 2;

    if (dealerIdx < 0 || dealerIdx >= currentQTable.size() || playerIdx < 0 || playerIdx >= currentQTable[dealerIdx].size()) {

        return; // Exit the function to avoid out-of-bounds access
    }

    double currentQ = currentQTable[dealerIdx][playerIdx][action];

    std::vector<std::vector<std::vector<double>>> &nextQTable = hasUsableAce ? QValsWithAce : QValsNoAce;

    if (action == 0 || playerHas > 21) { // if action is to stand (terminal state; player wins, player loses, player ties)

        currentQTable[dealerIdx][playerIdx][action] = currentQ + alpha * ( r - currentQ );

        //  Handling Terminal States:
        //      In Blackjack, a game round can end in one of three ways: the player wins,
        //      loses, or ties. This is called reaching a terminal state, as no further actions can be taken by the agent.
        //      For terminal states, the Q-learning update rule simplifies because there are no future expected rewards to
        //      consider. When the round ends, the update rule simplifies to:

        //          Q(s,a) ← Q(s,a)+α(r −Q(s,a))

        //  Where:
        //      ˆ r is the final reward from the round: +1 for a win,-1 for a loss, and 0 for a tie.
        //      ˆ There is no max_a′ Q(s′,a′) term because the round is over and there are no future states to consider.

        //  After the terminal state is reached, the Q-values for all actions taken in that round will be updated. The
        //  first update must use this simplified formula for the Q-value of the last action taken in the round.

    } else if (action == 1) { // else action is to hit (non-terminal state )

        int nxtDealerIdx = dealerShow - 1;
        int nxtPlayerIdx = playerHas - 2;

        if (nxtDealerIdx < 0 || nxtDealerIdx >= nextQTable.size() || nxtPlayerIdx < 0 || nxtPlayerIdx >= nextQTable[nxtDealerIdx].size()) {
            return; // Exit the function to avoid out-of-bounds access
        }

        double maxNextQ = std::max(nextQTable[nxtDealerIdx][nxtPlayerIdx][0], nextQTable[nxtDealerIdx][nxtPlayerIdx][1]);

        currentQTable[dealerIdx][playerIdx][action] = currentQ + alpha * ( r + gamma * maxNextQ - currentQ );

        //  Handling Non-Terminal States:
        //      Q-values for all actions taken before the terminal state must be updated in
        //      reverse order to reflect any changes to the Q-values of later states, starting with the second-to-last
        //      action. This practice allows for bootstrapping, so that the rewards received in terminal states are reflected
        //      in the expectations for earlier states. For these Q-value updates, use:

        //                  Q(s,a) ← Q(s,a) + α(r + γ * max Q(s′,a′) − Q(s,a))
        //                                               a′
        //  Where:
        //      ˆ r is 0 for all non-terminal states during the game, as rewards only come at the end of the round.
        //      ˆ max_a′ Q(s′,a′) is the maximum Q-value for the next state s′, representing the best possible future reward expectation.
    }
}
