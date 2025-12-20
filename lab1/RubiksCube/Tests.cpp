#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>
#include <string>
#include <vector>
#include "Face.hpp"
#include "RubiksCube.hpp"
#include "RubiksCubeUtils.hpp"

// Face 

class FaceTest : public ::testing::Test {
protected:
    void SetUp() override {
        face = Face(Color::White, 3);
    }
    Face face;
};

TEST_F(FaceTest, Initialization) {
    EXPECT_EQ(face.getSize(), 3);
    for (size_t i = 0; i < 3; ++i) {
        for (size_t j = 0; j < 3; ++j) {
            EXPECT_EQ(face.getColor(i, j), Color::White);
        }
    }
}

TEST_F(FaceTest, SetGetColor) {
    face.setColor(1, 1, Color::Red);
    EXPECT_EQ(face.getColor(1, 1), Color::Red);
    EXPECT_EQ(face.getColor(0, 0), Color::White);
}

TEST_F(FaceTest, RowOperations) {
    std::vector<Color> newRow = {Color::Red, Color::Green, Color::Blue};
    face.setRow(1, newRow);
    EXPECT_EQ(face.getRow(1), newRow);
}

TEST_F(FaceTest, ColumnOperations) {
    std::vector<Color> newCol = {Color::Yellow, Color::Orange, Color::White};
    face.setColumn(2, newCol);
    EXPECT_EQ(face.getColumn(2), newCol);
    
    EXPECT_EQ(face.getColor(0, 2), Color::Yellow);
    EXPECT_EQ(face.getColor(1, 2), Color::Orange);
    EXPECT_EQ(face.getColor(2, 2), Color::White);
}

TEST_F(FaceTest, RotationClockwise) {
    face.setRow(0, {Color::Red, Color::Red, Color::Red});
    face.setRow(1, {Color::Green, Color::Green, Color::Green});
    face.setRow(2, {Color::Blue, Color::Blue, Color::Blue});

    face.rotateClockwise();

    std::vector<Color> expected = {Color::Blue, Color::Green, Color::Red};
    EXPECT_EQ(face.getRow(0), expected);
}

TEST_F(FaceTest, RotationCounterClockwise) {
    face.setRow(0, {Color::Red, Color::Red, Color::Red});
    face.setRow(1, {Color::Green, Color::Green, Color::Green});
    face.setRow(2, {Color::Blue, Color::Blue, Color::Blue});

    face.rotateCounterClockwise();

    std::vector<Color> expected = {Color::Red, Color::Green, Color::Blue};
    EXPECT_EQ(face.getRow(0), expected);
}

//RubiksCube

class RubiksCubeTest : public ::testing::Test {
protected:
    void SetUp() override {
        cube = new RubiksCube(3);
    }
    void TearDown() override {
        delete cube;
    }
    RubiksCube* cube;
};

TEST_F(RubiksCubeTest, GetSetColor) {   
    cube->setColor(FaceType::Front, 0, 0, Color::Red);
    EXPECT_EQ(cube->getColor(FaceType::Front, 0, 0), Color::Red);
}

TEST_F(RubiksCubeTest, RotateAllFacesCoverage) {
   std::vector<FaceType> allFaces = {
        FaceType::Front, FaceType::Back, 
        FaceType::Up,    FaceType::Down, 
        FaceType::Left,  FaceType::Right
    };
    for (FaceType f : allFaces) {
        cube->rotateFace(f, true);
        EXPECT_FALSE(cube->isSolved());
        
        cube->rotateFace(f, false);
        EXPECT_TRUE(cube->isSolved());
    }
}

TEST_F(RubiksCubeTest, Shuffle) {
    cube->shuffle();
    EXPECT_FALSE(cube->isSolved());
}

TEST_F(RubiksCubeTest, IsSolvedCheck) {
    cube->setColor(FaceType::Front, 1, 1, Color::Red);
    EXPECT_FALSE(cube->isSolved());
    
    cube->setColor(FaceType::Front, 1, 1, Color::Blue);
    EXPECT_TRUE(cube->isSolved());
}



//Utils, Printer 


TEST(UtilsTest, ColorCharConversionsFull) {
    std::vector<std::pair<Color, char>> pairs = {
        {Color::White, 'W'}, {Color::Yellow, 'Y'},
        {Color::Blue, 'B'},  {Color::Green, 'G'},
        {Color::Red, 'R'},   {Color::Orange, 'O'}
    };

    for (auto p : pairs) {
        EXPECT_EQ(colorToChar(p.first), p.second);
    }
}


TEST(PrinterTest, OutputDoesNotCrash) {
    RubiksCube cube(3);
    ConsoleCubePrinter printer;
    
    testing::internal::CaptureStdout();
    printer.print(cube);
    std::string output = testing::internal::GetCapturedStdout();
   
    EXPECT_FALSE(output.empty());
    EXPECT_NE(output.find('W'), std::string::npos);
}


//FileLoader


class FileLoaderTest : public ::testing::Test {
protected:
    std::string filename = "test_cube.txt";
    
    void TearDown() override {
        std::remove(filename.c_str());
    }

    void CreateFile(const std::string& content) {
        std::ofstream out(filename);
        out << content;
        out.close();
    }
};

TEST_F(FileLoaderTest, LoadValid2x2) {
    std::string content = 
        "2\n"
        "BB\nBB\nGG\nGG\nWW\nWW\nYY\nYY\nRR\nRR\nOO\nOO\n";
    CreateFile(content);

    CubeTextFileLoader loader;
    RubiksCube cube = loader.loadFromFile(filename);
    EXPECT_EQ(cube.getSize(), 2);
    EXPECT_TRUE(cube.isSolved());
}

TEST_F(FileLoaderTest, LoadWithSpacesAndEmptyLines) {
    std::string content = 
        "\n\n3\n" 
        "B B B\nB B B\nB B B\n"
        "G G G\nG G G\nG G G\n"
        "W W W\nW W W\nW W W\n"
        "Y Y Y\nY Y Y\nY Y Y\n"
        "R R R\nR R R\nR R R\n"
        "O O O\nO O O\nO O O\n";
    CreateFile(content);

    CubeTextFileLoader loader;
    RubiksCube cube = loader.loadFromFile(filename);
    EXPECT_EQ(cube.getSize(), 3);
    EXPECT_TRUE(cube.isSolved());
}

TEST_F(FileLoaderTest, FileNotFound) {
    CubeTextFileLoader loader;
    EXPECT_THROW(loader.loadFromFile("non_existent_file.txt"), std::runtime_error);
}

TEST_F(FileLoaderTest, InvalidSize) {
    CreateFile("0\nBB\nBB"); 
    CubeTextFileLoader loader;
    EXPECT_THROW(loader.loadFromFile(filename), std::runtime_error);

    CreateFile("abc\nBB\nBB");
    EXPECT_THROW(loader.loadFromFile(filename), std::runtime_error);
}
    
TEST_F(FileLoaderTest, RowTooShort) {
    CreateFile("3\nBB");
    CubeTextFileLoader loader;
    EXPECT_THROW(loader.loadFromFile(filename), std::runtime_error);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}