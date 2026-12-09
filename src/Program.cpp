#include "../include/Program.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <ostream>
#include <sstream>
#include <stdexcept>

Program::Program( std::vector<std::string> &input_statements,
                std::vector<std::string> &input_values) {
    instructions = formatInstructions(input_statements);
    setVariablesValueFromInput(input_values);
    variables[0] = 0;
}

std::vector<std::string> Program::splitString(std::string &s) {
    std::vector<std::string> stringParts;

    std::string word;
    std::stringstream ss(s);
    while (ss >> word) {
        stringParts.push_back(word);
    }

    return stringParts;
}

void Program::setVariableToZero(std::string &variable) {
    int idx = getVariableIndex(variable);
    variables[idx] = 0;
}

std::string Program::removeLabelBrackets(std::string &label) {
    std::string formattedLabel = "";

    for (char &c : label) {
        if (c == '[' || c == ']') continue;
        formattedLabel.push_back(c);
    }

    return formattedLabel;
}

void Program::mapLabelToInstructionIndex(std::string &label, size_t instructionIndex) {
    labelInstructionIndex.try_emplace(label, instructionIndex);
}

Instruction Program::stringPartsToInstruction(std::vector<std::string> &stringParts, int instructionLineIndex) {
    Instruction instruction;
    for (size_t i = 0; i < stringParts.size(); i++) {
        if (stringParts[i] == "!=") {
            if ((i == 3 && stringParts.size() < 7) || 
                (i == 2 && stringParts.size() < 6)) {
                throw std::runtime_error("invalid instruction.");
            }
            if (i == 3) {
                std::string label = removeLabelBrackets(stringParts[0]);
                mapLabelToInstructionIndex(label, instructionLineIndex);
            }
            instruction.type = 3;
            instruction.variable = stringParts[i == 3 ? 2 : 1];
            instruction.target_label = stringParts[i == 3 ? 6 : 5];
            break;
        } else if (!stringParts[i].compare("<-")) {
            if (i == 2) {
                std::string label = removeLabelBrackets(stringParts[0]);
                mapLabelToInstructionIndex(label, instructionLineIndex);
            }
            instruction.variable = stringParts[i-1];

            if (stringParts[i+2] == "+") {
                instruction.type = 1;
            } else if (stringParts[i+2] == "-") {
                instruction.type = 2;
            } else {
                instruction.type = 0;
            }
            break;
        }

    }

    setVariableToZero(instruction.variable);

    return instruction;
}

// Formata as intruções de String para Instruction (struct)
std::vector<Instruction> Program::formatInstructions(
    const std::vector<std::string> &instructions) {
    std::vector<Instruction> formattedInstructions;

    int instructionLineIndex = 0;
    for (size_t i = 0; i < instructions.size(); i++) {
        std::string instructionStr = instructions[i];
        std::vector<std::string> splitted = splitString(instructionStr);

        if (splitted.empty() || splitted[0] == ";") continue;

        try {
            Instruction instruction = stringPartsToInstruction(splitted, instructionLineIndex);
            formattedInstructions.push_back(instruction);
            instructionLineIndex++;
        } catch (const std::runtime_error& e) {
            std::cerr << "Line " << i + 1 << ": " << e.what();
            std::exit(1);
        }
    }

    return formattedInstructions;
}

void Program::setVariablesValueFromInput(std::vector<std::string> &values) {
    for (size_t i = 0; i < values.size(); ++i) {
        int num = std::stoi(values[i]);
        if (num < 0) {
            throw std::invalid_argument("Invalid input " + values[i]);
        }
        if (i*2+1 >= variables.size()) return;
        int *variableVal = &variables[i*2+1];
        if (*variableVal == 0) variables[i*2+1] = num;
        else variables[i*2+1] = -1;
    }
}

void Program::printVariables() {
    std::cout << "{ ";
    for (size_t i = 0; i < variables.size(); ++i) {
        int *variableValue = &variables[i];

        if (*variableValue == -1) continue;
        if (i == 0) {
            std::cout << "Y = ";
        } else if (i % 2) {
            std::cout << "X" << (int) (i * 0.5 + 1) << " = ";
        } else {
            std::cout << "Z" << i * 0.5 << " = ";
        }
        if (i < variables.size()-1) {
            std::cout << *variableValue << ", ";
        } else {
            std::cout << *variableValue;
        }
    }
    std::cout << " }";
}

void Program::printSnapshot(int line) {
    std::cout << "(" << line << ", ";
    printVariables();
    std::cout << ")" << std::endl;
}

// De acordo com livro Y = 1, X1 = 2, Z1 = 3,...
int Program::getVariableIndex(std::string &variable) {
    char letter = variable[0];
    int num = variable.size() > 1 ? std::stoi(variable.substr(1)) : 0;

    if ((num > 0) && (letter == 'X' || letter == 'x')) {
        num = num*2 - 1;
    } else if ((num > 0) && (letter == 'Z' || letter == 'z')) {
        num *= 2;
    } else if (letter == 'Y' || letter == 'y') {
        num = 0;
    } else {
        throw std::runtime_error("invalid variable.");
    }

    if (num >= (int) variables.size()) {
        variables.resize(num+1, -1);
    }

    return num;
}

int Program::getInstructionIndexFromLabel(std::string &label) {
    int idx = instructions.size()+1;

    auto it = labelInstructionIndex.find(label);
    if (it != labelInstructionIndex.end()) {
        idx = it->second;
    }

    return idx;
}

// Simula a operação de incremento V <- V + 1
void Program::inc(Instruction &instruction) {
    int idx = getVariableIndex(instruction.variable);
    variables[idx]++;
}

// Simula a operação de decremento V <- V - 1
void Program::dec(Instruction &instruction) {
    int idx = getVariableIndex(instruction.variable);
    int *var = &variables[idx];
    if (*var > 0) {
        (*var)--;
    } 
}

// Simula a operação IF ... GOTO ... 
int Program::jump(Instruction &instruction) {
    int idx = getVariableIndex(instruction.variable);
    int *var = &variables[idx];

    if (*var != 0) {
        return getInstructionIndexFromLabel(instruction.target_label);
    }

    return -1;
}

void Program::run(bool verbose) {
    for (size_t i = 0; i < instructions.size();) {
        if (verbose) printSnapshot(i + 1);

        Instruction *instruction = &instructions[i];
        switch (instruction->type) {
            case 0:
                break;
            case 1:
                inc(*instruction);
                break;
            case 2:
                dec(*instruction);
                break;
            default:
                int instructionIndex = jump(*instruction);
                if (instructionIndex != -1) {
                    i = instructionIndex;
                    continue;
                }
                break;
        }
        i++;
    }

    if (verbose) printSnapshot(instructions.size() + 1);
    std::cout << "Out: Y = " << variables[0] << std::endl;
}