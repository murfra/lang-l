#include <iostream>
#include <string>
#include <vector>

#include "../include/Program.hpp"

using namespace std;

int main(int argc, char const *argv[]) {
    bool verbose = false;
    vector<string> input_values;
    vector<string> input_statements;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-v") == 0) {
            verbose = true;
        } else {
            input_values.push_back(argv[i]);
        }
    }

    string line;
    while(getline(cin, line, '\n')) {
        input_statements.push_back(line);
    }

    Program p = Program(input_statements, input_values);
    p.run(verbose);
    return 0;
}
