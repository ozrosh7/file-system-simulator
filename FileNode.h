#ifndef FILENODE_H
#define FILENODE_H

#include <string>
#include <unordered_map>
#include <ctime>

using namespace std;

struct FileNode {
    string name;
    bool isDirectory;
    int size;                                    // bytes (meaningful for files only)
    FileNode* parent;                            // parent pointer for cd .. navigation
    unordered_map<string, FileNode*> children;   // hashmap: O(1) child lookup
    time_t createdAt;

    // Constructor
    FileNode(const string& name, bool isDir, int size = 0, FileNode* parent = nullptr)
        : name(name), isDirectory(isDir), size(size), parent(parent) {
        createdAt = time(nullptr);
    }

    // Check if this node is the root
    bool isRoot() const {
        return parent == nullptr;
    }
};

#endif
