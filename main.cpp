#include "FileSystem.h"
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

// Split input string into tokens by spaces
vector<string> splitInput(const string& input) {
    vector<string> tokens;
    stringstream ss(input);
    string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int main() {
    FileSystem fs;
    string input;

    cout << "=== File System Simulator ===" << endl;
    cout << "Type 'help' for available commands." << endl;
    cout << endl;

    while (true) {
        cout << fs.currentPath() << "$ ";
        if (!getline(cin, input)) break;    // EOF check

        vector<string> tokens = splitInput(input);
        if (tokens.empty()) continue;

        string cmd = tokens[0];

        if (cmd == "exit" || cmd == "quit") {
            cout << "Goodbye!" << endl;
            break;
        }
        else if (cmd == "help") {
            cout << "Available commands:" << endl;
            cout << "  mkdir <name>        Create a directory" << endl;
            cout << "  touch <name> [size] Create a file with optional size in bytes" << endl;
            cout << "  ls                  List directory contents" << endl;
            cout << "  ls -R               List all contents recursively" << endl;
            cout << "  cd <path>           Change directory" << endl;
            cout << "  cd ..               Go to parent directory" << endl;
            cout << "  pwd                 Print working directory" << endl;
            cout << "  find <name>         Search for file or directory" << endl;
            cout << "  du                  Show disk usage" << endl;
            cout << "  rm <name>           Remove file or empty directory" << endl;
            cout << "  rm -rf <name>       Force remove directory and contents" << endl;
            cout << "  top <K>             Find K largest files" << endl;
            cout << "  cat <name>          Show file info" << endl;
            cout << "  tree                Display directory tree" << endl;
            cout << "  clear               Clear screen" << endl;
            cout << "  exit                Exit simulator" << endl;
        }
        else if (cmd == "mkdir") {
            if (tokens.size() < 2) {
                cout << "mkdir: missing operand" << endl;
            } else {
                fs.mkdir(tokens[1]);
            }
        }
        else if (cmd == "touch") {
            if (tokens.size() < 2) {
                cout << "touch: missing operand" << endl;
            } else {
                int size = 0;
                if (tokens.size() >= 3) {
                    try {
                        size = stoi(tokens[2]);
                    } catch (...) {
                        cout << "touch: invalid size" << endl;
                        continue;
                    }
                }
                fs.touch(tokens[1], size);
            }
        }
        else if (cmd == "ls") {
            if (tokens.size() >= 2 && tokens[1] == "-R") {
                fs.lsRecursive();     // BFS
            } else {
                fs.ls();              // simple children traversal
            }
        }
        else if (cmd == "cd") {
            if (tokens.size() < 2) {
                fs.cd("");            // cd with no args → root
            } else {
                fs.cd(tokens[1]);
            }
        }
        else if (cmd == "pwd") {
            cout << fs.pwd() << endl;
        }
        else if (cmd == "find") {
            if (tokens.size() < 2) {
                cout << "find: missing filename" << endl;
            } else {
                fs.find(tokens[1]);
            }
        }
        else if (cmd == "du") {
            fs.du();
        }
        else if (cmd == "rm") {
            if (tokens.size() < 2) {
                cout << "rm: missing operand" << endl;
            }
            else if (tokens[1] == "-rf" && tokens.size() >= 3) {
                fs.rmrf(tokens[2]);           // force recursive delete
            }
            else {
                fs.rm(tokens[1]);
            }
        }
        else if (cmd == "top") {
            if (tokens.size() < 2) {
                cout << "top: missing argument K" << endl;
            } else {
                try {
                    int k = stoi(tokens[1]);
                    fs.topK(k);
                } catch (...) {
                    cout << "top: invalid argument" << endl;
                }
            }
        }
        else if (cmd == "cat") {
            if (tokens.size() < 2) {
                cout << "cat: missing operand" << endl;
            } else {
                fs.cat(tokens[1]);
            }
        }
        else if (cmd == "tree") {
            fs.tree();
        }
        else if (cmd == "clear") {
            cout << "\033[2J\033[H";    // ANSI clear screen
        }
        else {
            cout << cmd << ": command not found" << endl;
        }
    }

    return 0;
}
