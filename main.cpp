// Created by ealph on 9/13/2025.

#include <iostream>
#include <string>
#include <limits>

// Player class so it keeps track of the name and score
class Player {
private:
    std::string name;
    int score;

public:
    Player(const std::string& n, int startScore) : name(n), score(startScore) {}

    const std::string& getName() const {
        // Returns by const reference to avoid copying the string
        return name;
    }

    int getScore() const {
        // Returns by value is alright for int
        return score;
    }

    bool hasWon(int target) const {
        return score >= target;
    }

    void addScore(int amount) {
        // It passes by value because we just need the number
        score += amount;
    }
};

// Using a Pointer to acees and modify the bonus value in memory
void addMove(Player& who, int step) {
    if (step >= 1 && step <= 3) {
        who.addToScore(step);
        std::cout << who.getName() << " added " << step
                  << ". New score = " << who.getScore() << "\n";
    } else {
       std::cout << "Invalid move. Choose 1, 2, or 3.\n";
    }
}

// Using a pointer to access and modify the bonus vlaue in memory
void useBonus(int* bonusPtr, Player& who) {
    if (bonusPtr == nullptr || *bonusPtr <= 0) {
        std::cout << "Bonus not avaible.\n";
        return;
    }
    who.addToScore(*bonusPtr); // *bonusPtr means the value the pointer is pointing to
    std::cout << who.getName() << " used the bonus! New score "
              << who.getScore() << "\n";
    *bonusPtr = 0 ;  // Set bonus to 0 so it can't be used again
}

// Always returns 1 or 2 in a predictable way
int compStep() {
    static bool toogle = false;
    toogle = !toogle;
    return toggle ? 1 : 2;
}

// Helper function to safely get integer input from the user
int getInput() {
    int input;
    std::cin >> input;

    // If the input fails it will then clear and retry
    while (std::cin.fail()) {
        std::cin.clear(); // clears the error state
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore invalid input
        std::cout << "Invalid input. Please try again. ";
        std::cin >> input;
    }

    return input;

}

    int main() {
        const int TARGET = 20;

    Player you("You", 0);
    Player computer("Computer", 0);
    int bonus = 2;
    bool quit = false;

    while (!quit) {
        std::cout << "\nYour score: " << you.getScore()
                  << " | Computer score: " << computer.getScore() << "\n";

        // Show menu
        std::cout << "Choose:\n";
        std::cout << "1. Add 1\n";
        std::cout << "2. Add 2\n";
        std::cout << "3. Add 3\n";
        std::cout << "4. Use bonus (+2)\n";
        std::cout << "5. Quit\n";
        std::cout << "Your choice: ";

        int choice = getInput();

        if (choice == 5) {
            std::cout << "You quit the game.\n";
            break;
        } else if (choice >= 1 && choice <= 3) {
            addMove(you, choice);
        } else if (choice ==4) {
            useBonus(&bonus, you);
        } else {
            std::cout << "Invalid choice. Please try again.\n";
            continue;
        }

        // Checks to see if you already won
        bool youWon = you.hasWon(TARGET);

        // Computers's turn only if user hasn't one yet
        if (!youWon) {
            int compChoice = compStep();
            std::cout << "Computer adds " << compChoice << ".\n";
            addMove(computer, compChoice);
        }

        // Checks who won
        bool compWon = computer.hasWon(TARGET);

        if (youWon && compWon) {
            std::cout << "\nIt's a tie! Both reached the target.\n";}
            break;
        } else if (youWon) {
            std::cout << "\nYou win! Final Score: " << you.getScore() << "\n";
            break;
        } esle if (compWon) {
            std::cout << "\nComputer wins! Final Score: " << computer.getScore() << "\n";
            break;
        }
    }

    std::cout << "Final score - You: " << you.getScore()
              << " | Computer: " << computer.getScore() << "\n";
    std::cout << "Game over. Thanks for playing!\n";

    return 0;
}




