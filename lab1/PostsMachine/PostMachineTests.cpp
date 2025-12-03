#include <gtest/gtest.h>
#include <memory>
#include <string>
#include <vector>
#include "Tape.hpp"
#include "Command.hpp"
#include "PostMachine.hpp"
#include "PostMachineUtils.hpp"

//Tape

class TapeTest : public ::testing::Test {
protected:
    Tape tape;
};

TEST_F(TapeTest, Initialization) {
    EXPECT_GE(tape.getData().size(), 50);
    EXPECT_EQ(tape.getPosition(), 0);
    EXPECT_EQ(tape.getCurrent(), TapeSymbol::ZERO);
}

TEST_F(TapeTest, SetGetCurrent) {
    tape.setCurrent(TapeSymbol::ONE);
    EXPECT_EQ(tape.getCurrent(), TapeSymbol::ONE);
    
    tape.setCurrent(TapeSymbol::ZERO);
    EXPECT_EQ(tape.getCurrent(), TapeSymbol::ZERO);
}

TEST_F(TapeTest, MoveRightSimple) {
    tape.moveHead(5);
    EXPECT_EQ(tape.getPosition(), 5);
}

TEST_F(TapeTest, MoveRightExpansion) {
    tape.moveHead(100);
    EXPECT_EQ(tape.getPosition(), 100);
    EXPECT_GE(tape.getData().size(), 101);
}

TEST_F(TapeTest, MoveLeftCheck) {
    tape.moveHead(5);
    tape.moveHead(-2);
    EXPECT_EQ(tape.getPosition(), 3);
}

TEST_F(TapeTest, MoveLeftExpansion) {
    tape.moveHead(2);
    tape.setCurrent(TapeSymbol::ONE); 
    tape.moveHead(-5); 
    EXPECT_EQ(tape.getPosition(), 0);
    const auto& data = tape.getData();
    EXPECT_EQ(data[5], TapeSymbol::ONE);
}

//PostMachine

class PostMachineTest : public ::testing::Test {
protected:
    PostMachine machine;
};

TEST_F(PostMachineTest, InitialState) {
    EXPECT_EQ(machine.getCurrentInstructionIndex(), 0);
    EXPECT_EQ(machine.getInstructionsCount(), 0);
}


TEST_F(PostMachineTest, SetIndexOutOfBounds) {
    machine.addInstruction(std::make_unique<MoveRight>());
    
    EXPECT_NO_THROW(machine.setCurrentInstructionIndex(0));
    EXPECT_NO_THROW(machine.setCurrentInstructionIndex(STOP_INSTRUCTION_INDEX));
    
    EXPECT_THROW(machine.setCurrentInstructionIndex(1), std::out_of_range);
    EXPECT_THROW(machine.setCurrentInstructionIndex(-5), std::out_of_range);
}

TEST_F(PostMachineTest, StepEmptyMachine) {
    EXPECT_FALSE(machine.step());
}

TEST_F(PostMachineTest, StepExecutionNormal) {
    machine.addInstruction(std::make_unique<Write>());
    machine.addInstruction(std::make_unique<MoveRight>());
    
    EXPECT_TRUE(machine.step());
    EXPECT_EQ(machine.read(), TapeSymbol::ONE);
    EXPECT_EQ(machine.getCurrentInstructionIndex(), 1);
    
    EXPECT_TRUE(machine.step());
    EXPECT_EQ(machine.getTape().getPosition(), 1);
    EXPECT_EQ(machine.getCurrentInstructionIndex(), 2);
    
    EXPECT_FALSE(machine.step());
}

//Command

TEST_F(PostMachineTest, CommandWriteErase) {
    auto writeCmd = std::make_unique<Write>();
    auto eraseCmd = std::make_unique<Erase>();
    
    writeCmd->execute(machine);
    EXPECT_EQ(machine.read(), TapeSymbol::ONE);
    
    eraseCmd->execute(machine);
    EXPECT_EQ(machine.read(), TapeSymbol::ZERO);
}

TEST_F(PostMachineTest, CommandMove) {
    auto left = std::make_unique<MoveLeft>();
    auto right = std::make_unique<MoveRight>();
    
    right->execute(machine);
    EXPECT_EQ(machine.getTape().getPosition(), 1);
    
    left->execute(machine);
    EXPECT_EQ(machine.getTape().getPosition(), 0);
}

TEST_F(PostMachineTest, CommandStop) {
    auto stop = std::make_unique<Stop>();
    stop->execute(machine);
    EXPECT_EQ(machine.getCurrentInstructionIndex(), STOP_INSTRUCTION_INDEX);
}

TEST_F(PostMachineTest, ConditionalJumpLogic) {
    for(int i=0; i<=20; i++) {
        machine.addInstruction(std::make_unique<MoveRight>());
    }

    auto jump = std::make_unique<ConditionalJump>(10, 20);

    machine.write(TapeSymbol::ZERO);
    jump->execute(machine);
    EXPECT_EQ(machine.getCurrentInstructionIndex(), 20);

    machine.write(TapeSymbol::ONE);
    jump->execute(machine);
    EXPECT_EQ(machine.getCurrentInstructionIndex(), 10);
}

//Utils

TEST(PrinterTest, PrintDoesNotCrash) {
    Tape tape;
    tape.setCurrent(TapeSymbol::ONE);
    TapeConsolePrinter printer;
    
    testing::internal::CaptureStdout();
    printer.printTape(tape);
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_FALSE(output.empty());
    EXPECT_NE(output.find('1'), std::string::npos);
    EXPECT_NE(output.find('^'), std::string::npos);
}

//Runner
TEST(RunnerTest, RunLogic) {
    PostMachine machine;
    TapeConsolePrinter printer;
    
    testing::internal::CaptureStdout();
    PostMachineRunner::run(machine, printer);
    std::string emptyOutput = testing::internal::GetCapturedStdout();
    EXPECT_NE(emptyOutput.find("Program is empty"), std::string::npos);
    
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}