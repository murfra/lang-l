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
    std::string formatted_label = "";
    for (size_t i = 0; i < label.size(); i++) {
        if (label[i] == '[' || label[i] == ']') continue;
        formatted_label.push_back(label[i]);
    }

    return formatted_label;
}

void Program::mapLabelToInstructionIndex(std::string &label, size_t instructionIndex) {
    labelInstructionIndex.try_emplace(label, instructionIndex);
}

Instruction Program::stringPartsToInstruction(std::vector<std::string> &stringParts, int index) {
    Instruction instruction;
    for (size_t i = 0; i < stringParts.size(); i++) {
        if (stringParts[i] == "!=") {
            if (i == 3 && stringParts.size() < 7 || 
                i == 2 && stringParts.size() < 6) {
                throw std::runtime_error("invalid instruction.");
            }
            if (i == 3) {
                std::string label = removeLabelBrackets(stringParts[0]);
                mapLabelToInstructionIndex(label, index);
            }
            // instruction.label = (i == 3) ? format_label(stringParts[0]) :  "";
            instruction.type = 3;

            instruction.variable = stringParts[i == 3 ? 2 : 1];

            instruction.target_label = stringParts[i == 3 ? 6 : 5];
            break;
        } else if (!stringParts[i].compare("<-")) {
            if (i == 2 && stringParts.size() < 6 || 
                i == 1 && stringParts.size() < 5) {
                throw std::runtime_error("invalid instruction");
            }
            if (i == 2) {
                std::string label = removeLabelBrackets(stringParts[0]);
                mapLabelToInstructionIndex(label, index);
            }
            // instruction.label = (i == 2) ? format_label(stringParts[0]) : "";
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

    int iidx = 0;
    for (size_t i = 0; i < instructions.size(); i++) {
        std::string instruction_str = instructions[i];
        std::vector<std::string> splitted = splitString(instruction_str);

        if (splitted.empty() || splitted[0] == ";") continue;

        try {
            Instruction instruction = stringPartsToInstruction(splitted, iidx);
            formattedInstructions.push_back(instruction);
            iidx++;
        } catch (const std::runtime_error& e) {
            std::cerr << "Line " << i + 1 << ": " << e.what();
            std::exit(1);
        }
    }

    return formattedInstructions;
}

// Coloca o valor da entrada (stdin) na variável que será utilizada pelo programa
void Program::setVariablesValueFromInput(std::vector<std::string> &values) {
    for (size_t i = 0; i < values.size(); ++i) {
        int num = std::stoi(values[i]);
        if (num < 0) {
            throw std::invalid_argument("Valor de entrada menor que 0: " + values[i]);
        }
        if (i*2+1 >= variables.size()) return;
        variables[i*2+1] = num;
    }
}

void Program::printVariables() {
    std::cout << "{ ";
    for (size_t i = 0; i < variables.size(); ++i) {
        if (variables[i] == -1) continue;
        if (i == 0) {
            std::cout << "Y = ";
        } else if (i % 2) {
            std::cout << "X" << (int) (i * 0.5 + 1) << " = ";
        } else {
            std::cout << "Z" << i * 0.5 << " = ";
        }
        if (i < variables.size()-1) {
            std::cout << variables[i] << ", ";
        } else {
            std::cout << variables[i];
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

    if (letter == 'X' || letter == 'x') {
        num = num*2 - 1;
    } else if (letter == 'Z' || letter == 'z') {
        num *= 2;
    } else if (letter == 'Y') {
        num = 0;
    }

    if (num >= variables.size()) {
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
void Program::add(Instruction &instruction) {
    int idx = getVariableIndex(instruction.variable);
    variables[idx]++;
}

// Simula a operação de decremento V <- V - 1
void Program::sub(Instruction &instruction) {
    int idx = getVariableIndex(instruction.variable);
    int *var = &variables[idx];
    if (*var > 0) {
        (*var)--;
    } 
}

// Simula a operação IF ... GOTO ... 
int Program::jump(int curr_line, Instruction &instruction) {
    int idx = getVariableIndex(instruction.variable);
    int *var = &variables[idx];

    if (*var != 0) {
        return getInstructionIndexFromLabel(instruction.target_label);
    }

    return ++curr_line;
}

void Program::run(bool verbose) {
    for (size_t i = 0; i < instructions.size();) {
        if (verbose) printSnapshot(i + 1);

        switch (instructions[i].type) {
            case 0:
                break;
            case 1:
                add(instructions[i]);
                break;
            case 2:
                sub(instructions[i]);
                break;
            default:
                i = jump(i, instructions[i]);
                continue;
        }
        i++;
    }

    if (verbose) printSnapshot(instructions.size() + 1);
    std::cout << "Out: Y = " << variables[0] << std::endl;
}