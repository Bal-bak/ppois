#include "RubiksCube.hpp"
#include <algorithm>
#include <random>
#include <stdexcept>

namespace {
	const int faceIndex(FaceType type) {
		switch (type) {
		case FaceType::Front: return 0;
		case FaceType::Back: return 1;
		case FaceType::Up: return 2;
		case FaceType::Down: return 3;
		case FaceType::Left: return 4;
		case FaceType::Right: return 5;
		}
		throw std::invalid_argument("Unknown FaceType");
	}
}

class Human{

};

const std::array<std::array<RubiksCube::AdjacentFace, 4>, COUNT_OF_FACES> RubiksCube::RelationshipTable = { {
	{{
		{FaceType::Up,false,true,false},
		{FaceType::Right,true,false,false},
		{FaceType::Down,true,true,true},
		{FaceType::Left,false,false,true},

	}},

	{{
		{FaceType::Up,true,true,true},
		{FaceType::Left,true,false,false},
		{FaceType::Down,false,true,false},
		{FaceType::Right,false,false,true},
	}},

	{{
		{FaceType::Back,true,true,false},
		{FaceType::Right,true,true,false},
		{FaceType::Front,true,true,false},
		{FaceType::Left,true,true,false},
	}},

	{{
		{FaceType::Front,false,true,false},
		{FaceType::Right,false,true,false},
		{FaceType::Back,false,true,false},
		{FaceType::Left,false,true,false},
	}},

	{{
		{FaceType::Up,true,false,false},
		{FaceType::Front,true,false,false},
		{FaceType::Down,true,false,false},
		{FaceType::Back,false,false,true},
	}},

	{{
		{FaceType::Up,false,false,true},
		{FaceType::Back,true,false,false},
		{FaceType::Down,false,false,false},
		{FaceType::Front,false,false,false},
	}}
} };

RubiksCube::RubiksCube(std::size_t size) {
	this->size = size;
	faces[faceIndex(FaceType::Front)] = Face(Color::Blue, size);
	faces[faceIndex(FaceType::Back)] = Face(Color::Green, size);
	faces[faceIndex(FaceType::Up)] = Face(Color::White, size);
	faces[faceIndex(FaceType::Down)] = Face(Color::Yellow, size);
	faces[faceIndex(FaceType::Left)] = Face(Color::Red, size);
	faces[faceIndex(FaceType::Right)] = Face(Color::Orange, size);

}

void RubiksCube::rotateFace(FaceType type, bool clockwise) {

	if (clockwise) faces[faceIndex(type)].rotateClockwise();
	else faces[faceIndex(type)].rotateCounterClockwise();
	auto neighbors = RelationshipTable[faceIndex(type)];

	std::vector<std::vector<Color>> lines(4);


	for (std::size_t i = 0; i < 4; i++) {
		lines[i] = getLine(neighbors[i]);
	}

	if (clockwise)
		std::rotate(lines.rbegin(), lines.rbegin() + 1, lines.rend());
	else
		std::rotate(lines.begin(), lines.begin() + 1, lines.end());

	for (std::size_t i = 0; i < 4; i++) {
		setLine(neighbors[i], lines[i]);
	}
}

Color RubiksCube::getColor(FaceType face, std::size_t row, std::size_t col) const {
	return getFace(face).getColor(row, col);
}

void RubiksCube::setColor(FaceType face, std::size_t row, std::size_t col, Color color) {
	getFace(face).setColor(row, col, color);
}

void RubiksCube::shuffle() {
	std::random_device rd;
	std::mt19937 rnd(rd());
	std::uniform_int_distribution<> faceDist(0, 5);
	std::uniform_int_distribution<> dirDist(0, 1);

	for (int i = 0; i < COUNT_OF_SHUFFLE_ITERATIONS; ++i) {
		FaceType face = static_cast<FaceType>(faceDist(rnd));
		bool clockwise = dirDist(rnd);
		rotateFace(face, clockwise);
	}
}

bool RubiksCube::isSolved() const {
	for (auto& face : faces) {
		Color faceColor = face.getColor(0, 0);
		for (int i = 0; i < size; i++)
			for (int j = 0; j < size; j++)
				if (face.getColor(i, j) != faceColor)
					return false;
	}
	return true;
}

std::size_t RubiksCube::getSize() const {
	return size;
}



const Face& RubiksCube::getFace(FaceType type) const {
	return faces[faceIndex(type)];
}

Face& RubiksCube::getFace(FaceType type) {
	return faces[faceIndex(type)];
}

std::vector<Color> RubiksCube::getLine(const RubiksCube::AdjacentFace& face) const {
	const Face& currentFace = faces[static_cast<int>(face.typeOfFace)];
	std::size_t strIndex = face.isFirstStr ? 0 : size - 1;

	std::vector<Color> line;
	if (face.isRow) {
		line = currentFace.getRow(strIndex);
	}
	else {
		line = currentFace.getColumn(strIndex);
	}

	if (face.reverse) {
		std::reverse(line.begin(), line.end());
	}
	return line;
}

void RubiksCube::setLine(const RubiksCube::AdjacentFace& face, const std::vector<Color>& line) {
	Face& currentFace = getFace(face.typeOfFace); 
	std::size_t strIndex = face.isFirstStr ? 0 : size - 1;

	std::vector<Color> toWrite = line;
	if (face.reverse) {
		std::reverse(toWrite.begin(), toWrite.end());
	}

	if (face.isRow) {
		currentFace.setRow(strIndex, toWrite);
	}
	else {
		currentFace.setColumn(strIndex, toWrite);
	}
}
