#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    bool used[10] = {false};
    int secret = 0;
    for (int i = 0; i < 4; ++i) {
        int digit;
        do {
            digit = std::rand() % 10;
        } while (used[digit] || (i == 0 && digit == 0));
        used[digit] = true;
        secret = secret * 10 + digit;
    }

    std::cout << "I have made a 4-digit number. Try to guess it!\n";

    int attempts = 0;
    while (true) {
        int guess;
        std::cout << "Enter your guess: ";
        std::cin >> guess;

        if (guess < 1000 || guess > 9999) {
            std::cout << "The guess must be a 4-digit number\n";
            continue;
        }
        ++attempts;

        int s[4], g[4];
        int tempSecret = secret, tempGuess = guess;
        for (int i = 3; i >= 0; --i) {
            s[i] = tempSecret % 10;
            g[i] = tempGuess % 10;
            tempSecret /= 10;
            tempGuess /= 10;
        }

        int bulls = 0;
        for (int i = 0; i < 4; ++i) {
            if (g[i] == s[i]) {
                ++bulls;
            }
        }

        int freqS[10] = {0}, freqG[10] = {0};
        for (int i = 0; i < 4; ++i) {
            ++freqS[s[i]];
            ++freqG[g[i]];
        }
        int common = 0;
        for (int d = 0; d < 10; ++d) {
            common += (freqS[d] < freqG[d] ? freqS[d] : freqG[d]);
        }
        int cows = common - bulls;

        std::cout << "Bulls: " << bulls << ", Cows: " << cows << "\n";

        if (bulls == 4) {
            std::cout << "You guessed the number " << secret
                      << " in " << attempts << " attempts\n";
            break;
        }
    }
    return 0;
}