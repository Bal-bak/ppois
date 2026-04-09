#include "Command.hpp"
#include "PostMachine.hpp"
#include "stdexcept"

const int RIGHT = 1;
const int LEFT = -1;

void MoveLeft::execute(PostMachine& machine) {
	machine.moveHead(LEFT);
}

void MoveRight::execute(PostMachine& machine) {
	machine.moveHead(RIGHT);
}

void Stop::execute(PostMachine& machine) {
	machine.setCurrentInstructionIndex(STOP_INSTRUCTION_INDEX);
}

void Write::execute(PostMachine& machine) {
	machine.write(TapeSymbol::ONE);
}

void Erase::execute(PostMachine& machine) {
	machine.write(TapeSymbol::ZERO);
}

ConditionalJump::ConditionalJump(int first, int second) {
	if (first < 0 || second < 0) {
		throw std::invalid_argument("ConditionalJump indices must be non-negative");
	}
	firstCondition = first;
	secondCondition = second;
}

void ConditionalJump::execute(PostMachine& machine) {
	std::size_t count = machine.getInstructionsCount();

	if (firstCondition >= count || secondCondition >= count) {
		throw std::out_of_range("ConditionalJump index out of instructions range");
	}

	if (machine.read() == TapeSymbol::ONE) {
		machine.setCurrentInstructionIndex(firstCondition);
	}
	else {
		machine.setCurrentInstructionIndex(secondCondition);
	}
}