#include "cave/cave.h"

#include <iostream>
#include <string>
#include <cstdlib>

int main(int argc, char** argv) {
    int width = 8;
    int height = 8;

    if (argc == 3) {
        width = std::atoi(argv[1]);
        height = std::atoi(argv[2]);
    }

    try {
        cave::Cave c(width, height);
        std::string input;

        while (true) {
            c.show();
            std::cout << "> ";
            if (!std::getline(std::cin, input) || input == "exit")
                break;
            c.command(input);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
