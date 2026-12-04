#include "../include/Program.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>

Program::Program( std::vector<std::string> &input_statements,
                std::vector<std::string> &input_values) {
    _instructions = format_instructions(input_statements);
    set_variables(input_values);
}

// Separa a string de entrada em pedaços
std::vector<std::string> Program::split_string(std::string &s) {
    std::vector<std::string> splitted_string;

    std::string word;
    std::stringstream ss(s);
    while (ss >> word) {
        splitted_string.push_back(word);
    }

    return splitted_string;
}

// Coloca 0 em uma variável que será utilizada
void Program::initialize_var(std::string &variable) {
    int idx = get_var_idx(variable);
    _variables[idx] = 0;
}

// Remove os [] da label no começo de uma instrução
std::string Program::format_label(std::string &label) {
    std::string formatted_label = "";
    for (size_t i = 0; i < label.size(); i++) {
        if (label[i] == '[' || label[i] == ']') continue;
        formatted_label.push_back(label[i]);
    }

    return formatted_label;
}

// Utiliza a string separada para criar uma Instruction (struct)
Instruction Program::build_instruction(std::vector<std::string> &vec_instructions) {
    Instruction instruction;
    for (size_t i = 0; i < vec_instructions.size(); i++) {
        if (vec_instructions[i] == "!=") {
            if (i == 3 && vec_instructions.size() < 7 || 
                i == 2 && vec_instructions.size() < 6) {
                throw std::runtime_error("invalid instruction.");
            }
            instruction.label = (i == 3) ? format_label(vec_instructions[0]) :  "";
            instruction.type = 3;

            instruction.variable = vec_instructions[i == 3 ? 2 : 1];

            instruction.target_label = vec_instructions[i == 3 ? 6 : 5];
            break;
        } else if (!vec_instructions[i].compare("<-")) {
            if (i == 2 && vec_instructions.size() < 6 || 
                i == 1 && vec_instructions.size() < 5) {
                throw std::runtime_error("invalid instruction");
            }
            instruction.label = (i == 2) ? format_label(vec_instructions[0]) : "";
            instruction.variable = vec_instructions[i-1];

            if (vec_instructions[i+2] == "+") {
                instruction.type = 1;
            } else if (vec_instructions[i+2] == "-") {
                instruction.type = 2;
            } else {
                instruction.type = 0;
            }
            break;
        }

    }

    initialize_var(instruction.variable);

    return instruction;
}

// Formata as intruções de String para Instruction (struct)
std::vector<Instruction> Program::format_instructions(
    const std::vector<std::string> &instructions) {
    std::vector<Instruction> formattedInstructions;

    for (size_t i = 0; i < instructions.size(); i++) {
        std::string instruction_str = instructions[i];
        std::vector<std::string> splitted = split_string(instruction_str);

        if (splitted.empty() || splitted[0] == ";") continue;

        try {
            Instruction instruction = build_instruction(splitted);
            formattedInstructions.push_back(instruction);
        } catch (const std::runtime_error& e) {
            std::cerr << "Line " << i + 1 << ": " << e.what();
            std::exit(1);
        }
    }

    return formattedInstructions;
}

// Coloca o valor da entrada (stdin) na variável que será utilizada pelo programa
void Program::set_variables(std::vector<std::string> &values) {
    for (size_t i = 0; i < values.size(); ++i) {
        int num = std::stoi(values[i]);
        if (num < 0) {
            throw std::invalid_argument("Valor de entrada menor que 0: " + values[i]);
        }
        if (i*2+1 >= _variables.size()) return;
        _variables[i*2+1] = num;
    }
}

void Program::print_variables() {
    std::cout << "{ ";
    for (size_t i = 0; i < _variables.size(); ++i) {
        if (_variables[i] == -1) continue;
        if (i == 0) {
            std::cout << "Y = ";
        } else if (i % 2) {
            std::cout << "X" << (int) (i * 0.5 + 1) << " = ";
        } else {
            std::cout << "Z" << i * 0.5 << " = ";
        }
        if (i < _variables.size()-1) {
            std::cout << _variables[i] << ", ";
        } else {
            std::cout << _variables[i];
        }
    }
    std::cout << " }";
}

void Program::print_snapshot(int line) {
    std::cout << "(" << line << ", ";
    print_variables();
    std::cout << ")" << std::endl;
}

// Descobre o índice de uma variável, de acordo com livro Y = 1, X1 = 2...
int Program::get_var_idx(std::string &variable) {
    char letter = variable[0];
    int num = variable.size() > 1 ? std::stoi(variable.substr(1)) : 0;

    if (letter == 'X' || letter == 'x') {
        num = num*2 - 1;
    } else if (letter == 'Z' || letter == 'z') {
        num *= 2;
    } else if (letter == 'Y') {
        num = 0;
    }

    if (num >= _variables.size()) {
        _variables.resize(num+1, -1);
    }

    return num;
}

// Descobre o índice da instrução que possui a label passada como parâmetro
int Program::get_label_idx(std::string &label) {
    int idx = _instructions.size()+1;

    for (size_t i = 0; i < _instructions.size(); i++) {
        if (_instructions[i].label == label) {
            idx = i;
            return idx;
        }
    }

    return idx;
}

// Simula a operação de atribuição V <- V
void Program::attr(Instruction &instruction) {
    int idx = get_var_idx(instruction.variable);
    _variables[idx] = _variables[idx];
}

// Simula a operação de incremento V <- V + 1
void Program::add(Instruction &instruction) {
    int idx = get_var_idx(instruction.variable);
    _variables[idx]++;
}

// Simula a operação de decremento V <- V - 1
void Program::sub(Instruction &instruction) {
    int idx = get_var_idx(instruction.variable);
    int *var = &_variables[idx];
    if (*var > 0) {
        (*var)--;
    } 
}

// Simula a operação IF ... GOTO ... 
int Program::jump(int curr_line, Instruction &instruction) {
    int idx = get_var_idx(instruction.variable);
    int *var = &_variables[idx];

    if (*var != 0) {
        return get_label_idx(instruction.target_label);
    }

    return ++curr_line;
}

// Executa o programa de acordo com o tipo (com base no livro) da instrução
void Program::run(bool verbose) {
    for (size_t i = 0; i < _instructions.size();) {
        if (verbose) print_snapshot(i + 1);

        switch (_instructions[i].type) {
            case 0:
                attr(_instructions[i]);
                break;
            case 1:
                add(_instructions[i]);
                break;
            case 2:
                sub(_instructions[i]);
                break;
            default:
                i = jump(i, _instructions[i]);
                continue;
        }
        i++;
    }
    if (verbose) print_snapshot(_instructions.size() + 1);
    else std::cout << "Out: Y = " << _variables[0] << std::endl;
}