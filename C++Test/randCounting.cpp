#include <iostream>
#include <cstdlib>   // for rand() and srand()
#include <ctime>     // for time()

using namespace std;

int main() {
    int One = 0, Two = 0, Three = 0, Four = 0, Five = 0;

    // Seed the random number generator
    srand(time(0));

    // Generate and count 5000 random numbers from 1 to 5
    for (int i = 1; i <= 5000; i++) {
        int random_num = 1 + rand() % 5;

        switch (random_num) {
            case 1:
                ++One;
                break;
            case 2:
                ++Two;
                break;
            case 3:
                ++Three;
                break;
            case 4:
                ++Four;
                break;
            case 5:
                ++Five;
                break;
        }
    }

    // Display results
    cout << "Number\tFrequency\n";
    cout << "1\t" << One << endl;
    cout << "2\t" << Two << endl;
    cout << "3\t" << Three << endl;
    cout << "4\t" << Four << endl;
    cout << "5\t" << Five << endl;

    return 0;
}
