#include <chrono>
#include <conio.h>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <thread>

const int TARGET_COUNT = 3;

void randomizeTargets(int& targetLoc);
void displayTargets(int targetLoc);
void mainGame(int duration, bool& gameLoop, std::string guide);
void countdown(int duration, std::string prompt = "");

int main()
{
    int selectedOption = 0, duration;
    bool gameLoop = true;
    std::string introText = "This game will challenge your accuracy skill.\n";
    std::string guide = R"(
Use your arrow keys to target, just like this:
+-----------+   +-----------+   +-----------+
| * |   |   |   |   | * |   |   |   |   | * |
+-----------+   +-----------+   +-----------+
      <-              |               ->
                      v
)";
    std::cout << introText << guide << "Ready to play? [Press any key to continue]";
    _getch();

    while (gameLoop) {
        system("cls");
        std::cout << "Duration:\n1.) 15s\n2.) 30s\n3.) 1min\n[Select an option from 1 to 3]\n";
        std::cin >> selectedOption;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        switch (selectedOption)
        {
        case 1: duration = 15; break;
        case 2: duration = 30; break;
        case 3: duration = 60; break;
        default: duration = 0; break;
        }

        if (duration) {
            std::cout << "[Press any key to start the game!]";
            _getch();
            countdown(3, "Starting in ");
            mainGame(duration, gameLoop, guide);
        }
    }

    return 0;
}

void mainGame(int duration, bool& gameLoop, std::string guide) {
    int targetLoc, elapsedSeconds = 0, key, points = 0, miss = 0, hits = 0;
    std::string confirmation;
    randomizeTargets(targetLoc);
    auto initialTime = std::chrono::steady_clock::now();
    
    while (elapsedSeconds < duration) {
        auto now = std::chrono::steady_clock::now();
        elapsedSeconds = std::chrono::duration_cast<std::chrono::seconds>(now - initialTime).count();

        system("cls");
        std::cout << points << " pts\t(" << duration - elapsedSeconds << "s left)\n";
        displayTargets(targetLoc);

        if (_kbhit()) { // only triggers when any key is pressed
            key = _getch();
            key = (key == 0 || key == 0xE0 ? _getch() : key); // checks if the key pressed is a special character, if it is, it will then determine the next scan code
    
            if (key == 75 && targetLoc == 1 || // left arrow
                key == 80 && targetLoc == 2 || // down arrow
                key == 77 && targetLoc == 3)   // right arrow
            {
                points++;
                hits++;
                randomizeTargets(targetLoc);
            }
            else if (key == 113) { // lowercase q
                std::cout << "buh-bye!";
                break;
            }
            else {
                if (points) points--;
                miss++;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // this controls how many times the loop iterates per milliseconds
    }

    double accuracy = static_cast<float>(hits) / (hits + miss) * 100.0;
    std::cout << "Accuracy: " << accuracy << '%'
    << "\nDuration: " << duration << '\n';
    
    while (true) {
        std::cout << "\nGame over! [Type 'y' to play again, 'n' to exit, or 'g' for guides]";
        std::cin >> confirmation;
        if (confirmation.length() > 1) continue; // aaccepts only single character like y, n, or g
        if (tolower(confirmation[0]) == 'y') break;
        else if (tolower(confirmation[0]) == 'n') {
            gameLoop = false;
            break;
        } else if (tolower(confirmation[0] == 'g')) {
            std::cout << guide;
            std::cout << "[Press any key to continue]";
            _getch();
            break;
        }
    }

}

void randomizeTargets(int& targetLoc) {
    static std::random_device rd;
    static std::mt19937 g(rd()); // seeded
    static std::uniform_int_distribution<int> dist(1, TARGET_COUNT);
    targetLoc = dist(g);
}

void displayTargets(int targetLoc) {
    std::cout << "+-----------+\n|";
    for (int i = 1; i <= TARGET_COUNT; i++) {
        std::cout << (targetLoc == i ? " * " : "   ") << '|';
    }
    std::cout << "\n+-----------+" << '\n';
}

void countdown(int duration, std::string prompt) {
    for (; duration > 0; duration--) {
        system("cls");
        std::cout << prompt << duration;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
