#include "Tape.hpp"

const int LENGTH_OF_LINE = 50;

Tape::Tape() {
	tape.resize(LENGTH_OF_LINE, TapeSymbol::ZERO);
	position = 0;
}
TapeSymbol Tape::getCurrent() const {
	return tape[position];
}
void Tape::setCurrent(TapeSymbol symbol) {
	tape[position] = symbol;
}
const std::vector<TapeSymbol>& Tape::getData() const {
	return tape;
}
int Tape::getPosition() const {
	return position;
}
void Tape::moveHead(int value) {
	position += value;
	if (position < 0) {
		int diff = -position;
		tape.insert(tape.begin(), diff, TapeSymbol::ZERO);
		position = 0;
	}
	else if (position >= tape.size()) {
		tape.resize(position + 1, TapeSymbol::ZERO);
	}
}