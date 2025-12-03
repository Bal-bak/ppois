#include <iostream>
#include "RubiksCube.hpp"
#include "RubiksCubeUtils.hpp"

void showMenu(const RubiksCube& cube) {
    ConsoleCubePrinter printer;
    printer.print(cube);
    std::cout << "1.New cube.\n" << "2.Load cube from file.\n" <<
        "3.Shuffle cube\n" << "4.Make a move.\n" << "5.Exit.\n" << "Choose:\n";
}
void isClockwise(RubiksCube& cube, FaceType face) {
    std::cout << "Turn clockwise? Y/N: ";
    char choice;
    std::cin >> choice;
    switch (choice) {
    case 'y': cube.rotateFace(face, true); break;
    case 'n': cube.rotateFace(face, false); break;
    }
    return;
}

void moveFace(RubiksCube& cube) {
    std::cout << "Enter the movement: ";
    char move;
    std::cin >> move;
    switch (move) {
    case 'f': isClockwise(cube, FaceType::Front); break;
    case 'b': isClockwise(cube, FaceType::Back); break;
    case 'u': isClockwise(cube, FaceType::Up); break;
    case 'd': isClockwise(cube, FaceType::Down); break;
    case 'r': isClockwise(cube, FaceType::Right); break;
    case 'l': isClockwise(cube, FaceType::Left); break;
    }
    return;
}

int main() {
    system("cls");
    try{
        std::size_t size;
        std::cout << "Enter the size of Rubiks Cube:";
        if (!(std::cin >> size) || size <= 0) {
            std::cerr << "Invalid size\n";
            return 1;
        }
        RubiksCube cube(size);
        CubeTextFileLoader loader;
        while (true) {
            system("cls");
            showMenu(cube);
            int choice;
            std::cin >> choice;
            switch (choice) {
            case 1: cube = RubiksCube(size); break;
            case 2: cube = loader.loadFromFile("Cube.txt"); break;
            case 3: cube.shuffle(); break;
            case 4: moveFace(cube); break;
            case 5: system("cls"); return 0;
            }
        }  
    }
    catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
}