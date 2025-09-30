#include <iostream>
#include <fstream>
#include <iomanip>
#include <random>
#include "Strategy.h"
#include "Blackjack.h"

using namespace std;

int main() {

    std::mt19937 generator(0);

    //        The main() function is responsible for running the Blackjack simulation, applying Q-learning, and out
    //    putting the final learned policy. It loops through multiple rounds of Blackjack, allowing the agent to play,
    //    learn from the outcomes, and update its Q-values based on the rewards received. After each iteration of
    //    rounds, the agent’s performance is evaluated by computing the average score. You will implement the
    //    following steps in the main() function:

    //    Step 1: Initialize the Game Environment Start by initializing the necessary components:

    //      + Imports and settings: Import the following headers

    //          -  <iostream>, <fstream>, <iomanip>, <random>, "Blackjack.h", and "Strategy.h"

    //          Use the following as the first statement within your main function: std::mt19937 generator(0);
    //          This will ensure consistency in the pseudo-random number generation between different C++
    //          implementations your various machines.

    //      + Blackjack environment: Create an instance of the Blackjack class, which will manage the flow of
    //      + the game and handle card drawing, player/dealer hands, and game rules.

    Blackjack blackjack = Blackjack();

    //      Strategy object: Create an instance of the Strategy class, which will manage the agent's Q-value
    //      tables and epsilon-greedy action selection. This object will be used to decide actions during the game
    //      and update the Q-values after each round.

    Strategy strategy = Strategy();

    //    Step 2: Simulate Rounds of Blackjack:

    for (int i = 1; i <= 100; ++i) { // for each of 100 iterations

        double totalReward = 0.0;

        for (int j = 0; j < 100000; ++j) { // Main game loop; run 100,000 rounds of Blackjack.

            // in each round:

            //    1. Start a new round: Use the startRound() function from the Blackjack class to initialize the player’s
            //     and dealer’s hands.

            blackjack.startRound();

            //    2. Agent’s decision loop:
            //      – The agent makes decisions (Hit or Stay) based on the current state (player’s hand and dealer’s upcard).

            //      – Use the decide() function from the Strategy class to select an action using epsilon-greedy selection.
            //      Always use the maximum value of the player’s hand that does not exceed 21.

            int dealerShow = blackjack.dealerHand[0];
            int playerHas = Blackjack::getMaxHandValue(blackjack.playerHand);
            bool usableAce = Blackjack::hasUsableAce(blackjack.playerHand);

            //      – Track state-action transitions: Store the player’s state-action transitions in a vector of integer vectors.
            //      A single transition during a round consists of:

            //      player’s hand value before calling decide, the action taken, resulting hand value, and whether there
            //      was a usable Ace before and after the action.

            //      This will allow you to update the Q-values in the appropriate tables after the round ends. If the
            //      transition is terminal, use a value larger than 21 for the next hand value in the vector to simplify
            //      logic in Q-value updates below.

            std::vector<std::vector<int>> stateActTransitions;

            //      – Continue drawing cards as long as the agent chooses to Hit, and update the player’s hand accordingly. End
            //      the loop when the player either chooses to Stay or busts (player’s hand value exceeds 21).

            int action;
            int playerHad;
            bool hadUsableAce;

            while (true) {
                action = strategy.decide(dealerShow, playerHas, usableAce);
                playerHad = playerHas;
                hadUsableAce = usableAce;

                if (action == 1) { // if the bot chooses to hit

                    blackjack.playerHand.push_back(Blackjack::drawCard());
                    playerHas = Blackjack::getMaxHandValue(blackjack.playerHand);
                    usableAce = Blackjack::hasUsableAce(blackjack.playerHand);

                }

                std::vector<int> state = {playerHad, action, playerHas, hadUsableAce,usableAce};

                stateActTransitions.push_back(state);

                if (action == 0 || playerHas > 21) {
                    break;
                }
            }

            //    3. End the round:
            //      – Call the endRound() method from the Blackjack class to determine the final result of the round (win, lose, or draw).
            //      – The agent receives a reward to update the terminal state: +1 for a win, -1 for a loss, and 0 for a draw

            int reward = blackjack.endRound();

            totalReward += reward;

            //    Step 3: Q-Value Updates After each round, update the Q-values in the appropriate table:

            //      + Terminal state update:

            //          – For the last action taken in the round, update the Q-value using the final reward.
            //          – Use the simplified update rule for terminal states, where there is no future reward to consider.

            //      + Non-Terminal state updates:

            //          – For all other actions taken earlier in the round (if any), update the Q-values using the full Q
            //            learning update rule, considering the next state’s maximum Q-value, with all non-terminal rewards
            //            being 0. Q-values of the next state must come from the correct table for accurate results, as the
            //            next state of the game may have introduced a usable ace or made one non-usable.

            //          – Perform the updates in reverse order, starting from the second-to-last action and working back
            //            ward through the round’s history. This ensures that the rewards received in terminal states are
            //            reflected in the expectations for earlier states.


            // stateActTransitions.push_back({playerHad, action, playerHas, hadUsableAce,usableAce});


            if (stateActTransitions.size() > 0 ) {

                bool previousUsableAce = stateActTransitions.back()[3];
                bool hasUsableAce = Blackjack::hasUsableAce(blackjack.playerHand);

                strategy.updateQVals(dealerShow, stateActTransitions.back()[0], stateActTransitions.back()[1], reward, stateActTransitions.back()[2], previousUsableAce, hasUsableAce);

                for (int i = stateActTransitions.size() - 2 ; i > 0 ; --i) {

                    strategy.updateQVals(dealerShow, stateActTransitions[i][0], stateActTransitions[i][1], 0, stateActTransitions[i][2], stateActTransitions[i][3], stateActTransitions[i][4]);
                }

            }

        }

    //    Step 4: Adjust Epsilon for Exploration.
    //
    //      After every iteration of 100,000 Blackjack rounds:

    //              Update the agent’s epsilon value using the decay rule:
    //
    //                  epsilon ← max(0.0001,epsilon − 0.01)

    //      This ensures that the agent explores less over-time, focusing more on exploiting what it has learned.

        strategy.epsilon = max(0.0001, strategy.epsilon - 0.01);

    //    Step 5: Print Average Score for the Iteration After every iteration of 100,000 Blackjack rounds, print the
    //            average value returned by the game’s endRound function with a fixed floating-point precision of 5.

        std::cout << "Iteration " << (i) << " average score: " << std::fixed << std::setprecision(5) << (totalReward / 100000) << std::endl;

    } // end of the 100 learning iterations.

    //    Step 6: Output the Results Once the simulation has run for 100 iterations:
    //
    //      Print the agent’s learned policy for both usable Ace and non-usable Ace scenarios.
    //
    //      For each dealer’s upcard and each player’s hand value between 14 and 21, inclusive, print whether the
    //      agent would choose to Hit (H) or Stay (S) based on the highest Q-value in the corresponding Q-value
    //      table. If both values are equal, select Hit.
    //
    //      Follow the spacing and style conventions displayed in the truncated sample output below.
    //
    //      Output the exact same contents to a text file named “C00XXXXXX-Policy.txt”, replacing the X’s
    //      with your ULID. Note: CLion may distort the whitespace alignment of your output text file, so use an
    //      independent text editor to verify the style of your output file.

    string filename = "C00513476-Policy.txt";

    std::ofstream outfile(filename);

    if (!outfile) {
        cerr << "Error: Could not open file " << filename << endl;
        return 1;
    }

    auto printPolicy = [&](const auto& QTable, const string& title) {
        cout << title << ":\nPlayerHas: 14 15 16 17 18 19 20 21\n";
        outfile << title << ":\nPlayerHas: 14 15 16 17 18 19 20 21\n";

        for (int dealer = 1; dealer <= 10; ++dealer) {
            cout << "Dealer " << dealer << ": ";
            outfile << "Dealer " << dealer << ": ";

            for (int player = 14; player <= 21; ++player) {
                char action = QTable[dealer - 1][player - 2][1] >= QTable[dealer - 1][player - 2][0] ? 'H' : 'S';
                cout << "  " << action;
                outfile << "  " << action;
            }
            cout << endl;
            outfile << endl;
        }
    };

    printPolicy(strategy.QValsWithAce, "With Usable Ace");
    printPolicy(strategy.QValsNoAce, "Without Usable Ace");


    outfile.close();

    //
    //
    //    EXAMPLE OUTPUT
    //
    //    After running the simulation, the program should print the policy in two tables: one for hands with a
    //    usable Ace and one for hands without. The output should look similar to the following:
    //
    //        Iteration 1 average score:-0.60471
    //        Iteration 2 average score:-0.60294
    //        Iteration 3 average score:-0.60308
    //        Iteration 4 average score:-0.60015
    //        Iteration 5 average score:-0.59482
    //        ...
    //        Iteration 100 average score:-0.06666
    //
    //        With Usable Ace:
    //        PlayerHas: 14 15 16 17 18 19 20 21
    //        Dealer 1:   H  H  H  H  H  S  S  S
    //        ...
    //        Dealer 10:  H  H  H  H  H  S  S  S

    //        Without Usable Ace:
    //        PlayerHas: 14 15 16 17 18 19 20 21
    //        Dealer 1:   H  H  H  H  S  S  S  S
    //        ...
    //        Dealer 10:  H  H  H  H  S  S  S  S

    return 0;

}