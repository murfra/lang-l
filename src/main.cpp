/*
* Project Name: Lang-L
* Author: Murilo Fragoso (murfra)
* Matrícula: 570701
**/
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "../include/Program.hpp"

using namespace std;

const string FILE_PATH = "";

void store_statements(vector<string> &statements) {
    string line;
    if (FILE_PATH.empty()) {
        while(getline(cin, line)) {
            statements.push_back(line);
        }
    } else {
        ifstream file(FILE_PATH, ios::in);
        if (!file.is_open()) {
            cerr << "Unable to open file";
            return;
        }
        while(getline(file, line)) {
            statements.push_back(line);
        }
    }
}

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

    store_statements(input_statements);

    Program p = Program(input_statements, input_values);
    p.run(verbose);
    return 0;
}
