#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include "FileNode.h"
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <iostream>
#include <algorithm>
#include <sstream>
#include <functional>

using namespace std;

class FileSystem {
private:
    FileNode* root;          // root of the N-ary tree (/)
    FileNode* current;       // current working directory

    // Helper: recursively delete a subtree
    void deleteSubtree(FileNode* node);

    // Helper: DFS to find files by name
    void findDFS(FileNode* node, const string& target, const string& path, vector<string>& results);

    // Helper: post-order DFS for disk usage
    int duPostOrder(FileNode* node, const string& path, vector<pair<string, int>>& results);

    // Helper: DFS to collect all files (for top-K)
    void collectFiles(FileNode* node, const string& path, vector<pair<string, int>>& files);

    // Helper: print tree with indentation (DFS)
    void printTree(FileNode* node, const string& prefix, bool isLast);

    // Helper: resolve a path string to a FileNode
    FileNode* resolvePath(const string& path);

public:
    FileSystem();
    ~FileSystem();

    // --- Tree Insertion ---
    void mkdir(const string& name);
    void touch(const string& name, int size = 0);

    // --- Traversal ---
    void ls();                          // list children
    void lsRecursive();                 // BFS level-order listing

    // --- Navigation (Stack + Hashmap) ---
    void cd(const string& path);
    string pwd();                       // path reconstruction via parent pointers

    // --- DFS ---
    void find(const string& name);      // recursive DFS search

    // --- Post-order DFS ---
    void du();                          // disk usage aggregation

    // --- Tree Deletion ---
    void rm(const string& name);
    void rmrf(const string& name);     // force recursive delete

    // --- Min-Heap ---
    void topK(int k);                   // top-K largest files

    // --- Visualization ---
    void tree();                        // DFS tree print

    // --- Utility ---
    void cat(const string& name);       // show file info
    string currentPath();               // for the prompt
};

#endif
