#include "PostMachineUtils.hpp"
#include <iostream>
#include <vector>
#include <iomanip>
const int VIEW_RADIUS = 10;

void TapeConsolePrinter::printTape(const Tape& tape) const {
    const std::vector<TapeSymbol>& data = tape.getData();
    int headPos = tape.getPosition();
    int size = data.size();

    int start = std::max(0, headPos - VIEW_RADIUS);
    int end = std::min(size - 1, headPos + VIEW_RADIUS);


    for (int i = start; i <= end; i++) {
        std::cout << std::setw(2) << static_cast<int>(data[i]);
    }
	std::cout << std::endl;
	for (int i = 0; i < tape.getData().size(); i++) {
		if (tape.getPosition() == i) {
			std::cout << std::setw(2) << "^";
		}
		else std::cout << std::setw(2) << " ";
	}
	std::cout << std::endl;
}

void PostMachineRunner::run(PostMachine& machine, TapeConsolePrinter& printer) {
    if (machine.getInstructionsCount() == 0) {
        std::cout << "Program is empty. Nothing to execute.\n";
        return;
    }

    int stepNumber = 0;

    std::cout << "=== Running of Post machine ===" << std::endl;

    while (machine.step()) {
        stepNumber++;
        std::cout << "After instruction N" << stepNumber << ":" << std::endl;
        printer.printTape(machine.getTape());
        std::cin.get();
    }

    std::cout << "=== End of program ===" << std::endl;
    std::cout << "Finale tape:" << std::endl;
    printer.printTape(machine.getTape());
}
