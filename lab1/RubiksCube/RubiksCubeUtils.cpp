#include "RubiksCubeUtils.hpp"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>

char colorToChar(Color c) {
	switch (c) {
	case Color::White:  return 'W';
	case Color::Yellow: return 'Y';
	case Color::Blue:   return 'B';
	case Color::Green:  return 'G';
	case Color::Red:    return 'R';
	case Color::Orange: return 'O';
	}
	return '?';
}

void ConsoleCubePrinter::printRow(const Face& face, std::size_t rowIndex) const {
	for (const auto& color : face.getRow(rowIndex)) {
		std::cout << std::setw(2) << colorToChar(color);
	}
}

void ConsoleCubePrinter::print(const RubiksCube& cube) const {
	std::size_t faceSize = cube.getSize();
	std::size_t cellWidth = 2;
	std::size_t indent = faceSize * cellWidth * 1;

	const Face& upFace = cube.getFace(FaceType::Up);
	for (std::size_t i = 0; i < faceSize; i++) {
		std::cout << std::string(indent, ' ');
		printRow(upFace, i);
		std::cout << std::endl;
	}
	const Face& leftFace = cube.getFace(FaceType::Left);
	const Face& frontFace = cube.getFace(FaceType::Front);
	const Face& rightFace = cube.getFace(FaceType::Right);
	const Face& backFace = cube.getFace(FaceType::Back);
	for (int i = 0; i < faceSize; i++) {
		printRow(leftFace, i);
		printRow(frontFace, i);
		printRow(rightFace, i);	
		printRow(backFace, i);
		std::cout << std::endl;
	}
	const Face& downFace = cube.getFace(FaceType::Down);
	for (std::size_t i = 0; i < faceSize; i++) {
		std::cout << std::string(indent, ' ');
		printRow(downFace, i);
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

std::size_t CubeTextFileLoader::readCubeSize(std::ifstream& file) {
	std::string line;
	std::size_t size = 0;
	while (std::getline(file, line)) {
		if (line.empty()) continue;
		std::stringstream ss(line);
		if (!(ss >> size) || size == 0)
			throw std::runtime_error("Invalid cube size in file: " + line);
		return size;		
	}
	throw std::runtime_error("No cube size found in file");
}

void CubeTextFileLoader::readFace(std::ifstream& file, RubiksCube& cube, FaceType face) {
	std::size_t row = 0;
    while (row < cube.getSize()) {
		std::string line;
		if (!std::getline(file, line))
			throw std::runtime_error("Unexpected end of file while reading face!");
		
		if (line.empty()) continue;

		line.erase(std::remove(line.begin(), line.end(), ' '), line.end());

		if (line.size() < cube.getSize())
			throw std::runtime_error("Row too short on face");

		for (std::size_t col = 0; col < cube.getSize(); col++) {
			cube.setColor(face, row, col, charToColor(line[col]));
		}
		row++;
	}
}

RubiksCube CubeTextFileLoader::loadFromFile(const std::string& filename) {
	std::ifstream file(filename);
	if (!file.is_open())
		throw std::runtime_error("Cannot open file: " + filename);
	
	std::size_t size = readCubeSize(file);
	RubiksCube cube(size);

	FaceType faces[COUNT_OF_FACES] = { 
		FaceType::Front, FaceType::Back, 
		FaceType::Up, FaceType::Down, 
		FaceType::Left, FaceType::Right 
	};
	
	for (FaceType face : faces) {
		readFace(file, cube, face);
	}
		
	return cube;
}

Color CubeTextFileLoader::charToColor(char c) {
	switch (c) {
	case 'W': return Color::White;
	case 'Y': return Color::Yellow;
	case 'B': return Color::Blue;
	case 'G': return Color::Green;
	case 'R': return Color::Red;
	case 'O': return Color::Orange;
	}
	throw std::invalid_argument(std::string("Unknown color character: ") + c);
}