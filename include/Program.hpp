#ifndef PROGRAM_HPP
#define PROGRAM_HPP

#include <string>
#include <unordered_map>
#include <vector>

typedef struct {
    int type;           // 0 (v <- v) , 1 (v <- v+1), 2 (v <- v-1), 3 (if ... goto ...)
    std::string variable;    // No caso do IF ... é a variável != 0
    std::string target_label;
} Instruction;

class Program {
private:
    std::vector<int> variables;
    std::vector<Instruction> instructions;
    std::unordered_map<std::string, size_t> labelInstructionIndex;

    std::vector<std::string> splitString(std::string &s);
    std::vector<Instruction> formatInstructions(const std::vector<std::string>
                                                &instructions);
    Instruction stringPartsToInstruction(std::vector<std::string> &stringParts, int index);
    std::string removeLabelBrackets(std::string &label);

    void mapLabelToInstructionIndex(std::string &label, size_t instructionIndex);
    void setVariableToZero(std::string &variable);
    void setVariablesValueFromInput(std::vector<std::string> &values);
    void printVariables();
    void printSnapshot(int line);
    void add(Instruction &instruction);
    void sub(Instruction &instruction);

    int getVariableIndex(std::string &variable);
    int getInstructionIndexFromLabel(std::string &label);
    int jump(int curr_line, Instruction &instruction);

public:
    Program(std::vector<std::string> &input_statements,
            std::vector<std::string> &input_values);

    void run(bool verbose);
};

#endif