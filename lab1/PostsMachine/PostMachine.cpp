#include "PostMachine.hpp" 
#include "Command.hpp"
#include <iostream>      

PostMachine::PostMachine(){
    currentInstructionIndex = 0;
} 

int PostMachine::getCurrentInstructionIndex() const {
    return currentInstructionIndex;
}

void PostMachine::setCurrentInstructionIndex(int index) {
    if (index != STOP_INSTRUCTION_INDEX &&
        (index < 0 || index >= instructions.size())) {
        throw std::out_of_range("Instruction index out of range");
    }
    currentInstructionIndex = index;
}

const Tape& PostMachine::getTape() const {
    return tape;
}

void PostMachine::addInstruction(std::unique_ptr<Command> command) {
    if (!command) {
        throw std::invalid_argument("Cannot add null command");
    }
    instructions.push_back(std::move(command));
}

std::size_t PostMachine::getInstructionsCount() const {
    return instructions.size(); 
}


bool PostMachine::step() {
    if (currentInstructionIndex < 0 || currentInstructionIndex >= instructions.size())
        return false;

    int prev = currentInstructionIndex;

    instructions[currentInstructionIndex]->execute(*this);

    if (currentInstructionIndex == prev)
        currentInstructionIndex++;

    return true;
}

void PostMachine::moveHead(int side) {
    tape.moveHead(side);
}

TapeSymbol PostMachine::read() const {
    return tape.getCurrent();
}

void PostMachine::write(TapeSymbol s) {
    tape.setCurrent(s);
}
