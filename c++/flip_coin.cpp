#include <iostream>
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()

using namespace std;

int main() {
    // 1. Seed the random number generator
    // This ensures we get different results every time we run the program.
    srand(static_cast<unsigned int>(time(0)));

    char playAgain = 'y';

    cout << "--- COIN FLIPPER ---" << endl;

    while (playAgain == 'y' || playAgain == 'Y') {
        cout << "\nFlipping the coin..." << endl;

        // 2. Generate a random number: 0 or 1
        // rand() % 2 returns the remainder of division by 2.
        // The only possible remainders are 0 or 1.
        int result = rand() % 2;

        if (result == 0) {
            cout << "Result: HEADS" << endl;
        } else {
            cout << "Result: TAILS" << endl;
        }

        cout << "\nFlip again? (y/n): ";
        cin >> playAgain;
    }

    cout << "Thanks for playing!" << endl;

    return 0;
}