#ifndef PROGRAM_HPP
#define PROGRAM_HPP

#include <string>
#include <vector>

typedef struct {
    int type;           // 0 (v <- v) , 1 (v <- v+1), 2 (v <- v-1), 3 (if ... goto ...)
    std::string label;
    std::string variable;    // No caso do IF ... é a variável != 0
    std::string target_label;
} Instruction;

class Program {
private:
    std::vector<int> _variables;
    std::vector<Instruction> _instructions;

    std::vector<std::string> split_string(std::string &s);
    std::vector<Instruction> format_instructions(const std::vector<std::string>
                                                &instructions);
    Instruction build_instruction(std::vector<std::string>
                                &vec_instructions);

    std::string format_label(std::string &label);
    void initialize_var(std::string &variable);
    void set_variables(std::vector<std::string> &values);
    void print_variables();
    void print_snapshot(int line);
    void attr(Instruction &instruction);
    void add(Instruction &instruction);
    void sub(Instruction &instruction);

    int get_var_idx(std::string &variable);
    int get_label_idx(std::string &label);
    int jump(int curr_line, Instruction &instruction);

public:
    Program(std::vector<std::string> &input_statements,
            std::vector<std::string> &input_values);

    void run(bool verbose);
};

#endif