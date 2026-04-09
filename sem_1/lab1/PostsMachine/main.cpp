#include "PostMachine.hpp"
#include "Command.hpp"
#include "PostMachineUtils.hpp"
#include <iostream>
#include <memory>

int main() {
    PostMachine machine;
    int choice;

    while (true) {
        system("cls");
        std::cout << "\nSelect a command to add:" << std::endl;
        std::cout << "1 - MoveLeft\n2 - MoveRight\n3 - Write\n4 - Erase\n5 - ConditionalJump\n6 - Stop\n0 - Done\n";
        std::cout << "Your choice: ";
        std::cin >> choice;

        if (choice == 0) break;

        switch (choice) {
        case 1:
            machine.addInstruction(std::make_unique<MoveLeft>());
            break;
        case 2:
            machine.addInstruction(std::make_unique<MoveRight>());
            break;
        case 3:
            machine.addInstruction(std::make_unique<Write>());
            break;
        case 4:
            machine.addInstruction(std::make_unique<Erase>());
            break;
        case 5: {
            int first, second;
            std::cout << "Enter the jump index if the tape cell is 1: ";
            std::cin >> first;
            std::cout << "Enter the jump index if the tape cell is 0: ";
            std::cin >> second;
            machine.addInstruction(std::make_unique<ConditionalJump>(first, second));
            break;
        }
        case 6:
            machine.addInstruction(std::make_unique<Stop>());
            break;
        default:
            std::cout << "Invalid choice, please try again.\n";
        }
    }
    system("cls");

    TapeConsolePrinter printer;
    PostMachineRunner::run(machine, printer);

    return 0;
}