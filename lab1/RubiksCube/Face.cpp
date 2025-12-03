#include "Face.hpp"
#include <stdexcept>

Face::Face(Color color, std::size_t size) : cells(size, std::vector<Color>(size, color)){}

void Face::rotateClockwise() {
	size_t n = cells.size();
	std::vector<std::vector<Color>> newFace(n, std::vector<Color>(n));
	for (size_t i = 0; i < n; i++) {
		for (size_t j = 0; j < n; j++) {
			newFace[j][n - 1 - i] = cells[i][j];
		}
	}
	cells = newFace;
}

void Face::rotateCounterClockwise() {
	size_t n = cells.size();
	std::vector<std::vector<Color>> newFace(n, std::vector<Color>(n));
	for (size_t i = 0; i < n; i++) {
		for (size_t j = 0; j < n; j++) {
			newFace[n - 1 - j][i] = cells[i][j];
		}
	}
	cells = newFace;
}

std::size_t Face::getSize() const {
	return cells.size();
}

Color Face::getColor(std::size_t row, std::size_t col) const {
	if (row >= cells.size() || col >= cells.size()) {
		throw std::out_of_range("Face::getColor index out of range");
	}
	return cells[row][col];
} 

void Face::setColor(std::size_t row, std::size_t col, Color cellColor) {
	if (row >= cells.size() || col >= cells.size()) {
		throw std::out_of_range("Face::setColor index out of range");
	}
	cells[row][col] = cellColor;
}

std::vector<Color> Face::getRow(std::size_t rowIndex) const {
	if (rowIndex >= cells.size()) {
		throw std::out_of_range("getRow: rowIndex out of range");
	}
	return cells[rowIndex];
}

void Face::setRow(std::size_t rowIndex, const std::vector<Color>& newRow) {
	if (rowIndex >= cells.size() || newRow.size() != cells.size()) {
		throw std::invalid_argument("setRow: invalid arguments");
	}
	cells[rowIndex] = newRow;
}

std::vector<Color> Face::getColumn(std::size_t columnIndex) const {
	if (columnIndex >= cells.size()) {
		throw std::out_of_range("getColumn: columnIndex out of range");
	}
	std::vector<Color> column(cells.size());
	for (std::size_t i = 0; i < cells.size(); i++) {
		column[i] = cells[i][columnIndex];
	}
	return column;
}

void Face::setColumn(std::size_t columnIndex, const std::vector<Color>& newColumn) {
	if (columnIndex >= cells.size() || newColumn.size() != cells.size()) {
		throw std::invalid_argument("setColumn: invalid arguments");
	}
	for (std::size_t i = 0; i < cells.size(); i++) {
		cells[i][columnIndex] = newColumn[i];
	}

}