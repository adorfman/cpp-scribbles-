#include <iostream>
#include <cstdlib>

int main() {

    while(true)
    {
        int num; // = std::cin.get();

        std::cin >> num;

        int fmod = num % 5;
        int bmod = num % 3;

        if ( fmod == 0 ) {
            std::cout << "Fizz";
        }
        if ( bmod == 0 ) {
            std::cout << "buzz";
        }
        if ( fmod != 0 && bmod != 0 ) {
            std::cout << num;
        }

        std::cout <<  std::endl;

    }

}
