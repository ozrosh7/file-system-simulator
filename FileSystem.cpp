#include "FileSystem.h"

// ========================================================
// Constructor / Destructor
// ========================================================

FileSystem::FileSystem() {
    root = new FileNode("/", true);    // root directory
    current = root;
}

FileSystem::~FileSystem() {
    deleteSubtree(root);
}

// ========================================================
// HELPER: Recursively delete a subtree (post-order)
// ========================================================
void FileSystem::deleteSubtree(FileNode* node) {
    if (!node) return;
    for (auto& pair : node->children) {
        deleteSubtree(pair.second);
    }
    delete node;
}

// ========================================================
// mkdir — N-ary Tree Insertion
// ========================================================
// Adds a new directory node as a child of the current node.
// Time: O(1) average (hashmap insertion)
void FileSystem::mkdir(const string& name) {
    if (name.empty()) {
        cout << "mkdir: missing operand" << endl;
        return;
    }
    if (current->children.find(name) != current->children.end()) {
        cout << "mkdir: cannot create directory '" << name << "': File exists" << endl;
        return;
    }
    FileNode* dir = new FileNode(name, true, 0, current);
    current->children[name] = dir;     // hashmap insert: O(1)
}

// ========================================================
// touch — Tree Leaf Insertion
// ========================================================
// Adds a new file node (leaf) as a child of the current node.
// Time: O(1) average (hashmap insertion)
void FileSystem::touch(const string& name, int size) {
    if (name.empty()) {
        cout << "touch: missing operand" << endl;
        return;
    }
    if (current->children.find(name) != current->children.end()) {
        // File already exists — update size (like real touch updates timestamp)
        if (!current->children[name]->isDirectory) {
            current->children[name]->size = size;
        } else {
            cout << "touch: '" << name << "' is a directory" << endl;
        }
        return;
    }
    FileNode* file = new FileNode(name, false, size, current);
    current->children[name] = file;    // hashmap insert: O(1)
}

// ========================================================
// ls — Children Traversal
// ========================================================
// Lists all children of the current directory.
// Time: O(C) where C = number of children
void FileSystem::ls() {
    if (current->children.empty()) {
        return;  // empty directory, print nothing
    }

    // Collect and sort names for clean output
    vector<string> names;
    for (auto& pair : current->children) {
        names.push_back(pair.first);
    }
    sort(names.begin(), names.end());

    for (const string& name : names) {
        FileNode* child = current->children[name];
        if (child->isDirectory) {
            cout << name << "/" << endl;
        } else {
            cout << name << " (" << child->size << " bytes)" << endl;
        }
    }
}

// ========================================================
// ls -R — BFS (Breadth-First Search / Level-Order Traversal)
// ========================================================
// Uses a QUEUE to traverse the tree level by level.
// This is classic BFS on an N-ary tree.
// Time: O(N) where N = total nodes in subtree
void FileSystem::lsRecursive() {
    queue<pair<FileNode*, string>> bfsQueue;     // BFS queue
    string basePath = pwd();
    bfsQueue.push({current, basePath});

    while (!bfsQueue.empty()) {
        auto [node, path] = bfsQueue.front();
        bfsQueue.pop();

        // Print this directory's contents
        cout << path << ":" << endl;

        vector<string> names;
        for (auto& pair : node->children) {
            names.push_back(pair.first);
        }
        sort(names.begin(), names.end());

        for (const string& name : names) {
            FileNode* child = node->children[name];
            if (child->isDirectory) {
                cout << "  " << name << "/" << endl;
                // Enqueue subdirectory for BFS
                string childPath = (path == "/") ? "/" + name : path + "/" + name;
                bfsQueue.push({child, childPath});
            } else {
                cout << "  " << name << " (" << child->size << " bytes)" << endl;
            }
        }
        cout << endl;
    }
}

// ========================================================
// cd — Hashmap Lookup + Parent Pointer (Stack-based)
// ========================================================
// Navigates to a directory using O(1) hashmap lookups.
// Supports: cd <name>, cd .., cd /, cd /path/to/dir, cd path/to/dir
// Time: O(D) where D = depth of path components
void FileSystem::cd(const string& path) {
    if (path.empty()) {
        current = root;    // cd with no args goes to root
        return;
    }

    FileNode* target = resolvePath(path);
    if (!target) {
        cout << "cd: no such file or directory: " << path << endl;
        return;
    }
    if (!target->isDirectory) {
        cout << "cd: not a directory: " << path << endl;
        return;
    }
    current = target;
}

// ========================================================
// resolvePath — Path Resolution using Hashmap + Stack
// ========================================================
// Resolves a path string (absolute or relative) to a FileNode.
// Uses hashmap for O(1) lookup at each level.
// ".." uses parent pointer (stack-like upward traversal).
FileNode* FileSystem::resolvePath(const string& path) {
    if (path.empty()) return current;

    FileNode* node;
    string cleanPath = path;

    // Absolute vs relative path
    if (cleanPath[0] == '/') {
        node = root;
        cleanPath = cleanPath.substr(1);    // remove leading /
    } else {
        node = current;
    }

    // Split path by '/' and traverse
    stringstream ss(cleanPath);
    string token;
    while (getline(ss, token, '/')) {
        if (token.empty() || token == ".") {
            continue;                        // skip empty tokens and "."
        }
        if (token == "..") {
            // Parent pointer traversal (stack pop equivalent)
            if (node->parent) {
                node = node->parent;
            }
            // If at root, stay at root (like real Unix)
        } else {
            // Hashmap lookup: O(1)
            auto it = node->children.find(token);
            if (it == node->children.end()) {
                return nullptr;              // path does not exist
            }
            node = it->second;
        }
    }
    return node;
}

// ========================================================
// pwd — Path Reconstruction via Parent Pointers
// ========================================================
// Walks from current node to root using parent pointers.
// Uses a STACK to reverse the path order.
// Time: O(D) where D = depth of current directory
string FileSystem::pwd() {
    if (current == root) return "/";

    stack<string> pathStack;              // stack to reverse the path
    FileNode* node = current;

    // Walk up using parent pointers
    while (node != root) {
        pathStack.push(node->name);
        node = node->parent;
    }

    // Pop stack to build path (root → current)
    string path;
    while (!pathStack.empty()) {
        path += "/" + pathStack.top();
        pathStack.pop();
    }
    return path;
}

// ========================================================
// find — DFS (Depth-First Search) on N-ary Tree
// ========================================================
// Recursively searches the entire subtree for files matching
// the given name. Classic DFS traversal.
// Time: O(N) where N = total nodes in subtree
void FileSystem::find(const string& name) {
    if (name.empty()) {
        cout << "find: missing filename" << endl;
        return;
    }
    vector<string> results;
    findDFS(current, name, pwd(), results);

    if (results.empty()) {
        cout << "find: '" << name << "' not found" << endl;
    } else {
        for (const string& path : results) {
            cout << path << endl;
        }
    }
}

// DFS helper — explores each child recursively before backtracking
void FileSystem::findDFS(FileNode* node, const string& target, const string& path, vector<string>& results) {
    // Check current node
    if (node->name == target) {
        results.push_back(path);
    }

    // Recurse into all children (DFS)
    for (auto& pair : node->children) {
        string childPath = (path == "/") ? "/" + pair.first : path + "/" + pair.first;
        findDFS(pair.second, target, childPath, results);
    }
}

// ========================================================
// du — Post-Order DFS (Children Before Parent)
// ========================================================
// Computes disk usage by traversing children FIRST, then
// aggregating sizes at the parent. This is post-order traversal.
// Time: O(N) where N = total nodes in subtree
void FileSystem::du() {
    vector<pair<string, int>> results;    // (path, totalSize)
    string basePath = pwd();
    int total = duPostOrder(current, basePath, results);

    for (auto& [path, size] : results) {
        cout << size << "\t" << path << endl;
    }
    cout << total << "\t" << basePath << " (total)" << endl;
}

// Post-order DFS helper
// Process all children FIRST, then compute this node's total
int FileSystem::duPostOrder(FileNode* node, const string& path, vector<pair<string, int>>& results) {
    if (!node->isDirectory) {
        return node->size;                // leaf file: return its size
    }

    int totalSize = 0;

    // POST-ORDER: recurse into children first
    for (auto& pair : node->children) {
        string childPath = (path == "/") ? "/" + pair.first : path + "/" + pair.first;
        int childSize = duPostOrder(pair.second, childPath, results);
        totalSize += childSize;
    }

    // Then process this node (post-order)
    if (node != current) {   // don't double-print the starting directory
        results.push_back({path, totalSize});
    }

    return totalSize;
}

// ========================================================
// rm — Subtree Deletion
// ========================================================
// Removes a file or directory (and all its contents).
// Uses recursive post-order deletion to free memory.
// Time: O(S) where S = size of subtree being deleted
void FileSystem::rm(const string& name) {
    if (name.empty()) {
        cout << "rm: missing operand" << endl;
        return;
    }

    auto it = current->children.find(name);    // O(1) hashmap lookup
    if (it == current->children.end()) {
        cout << "rm: cannot remove '" << name << "': No such file or directory" << endl;
        return;
    }

    FileNode* target = it->second;

    // Safety check: don't rm non-empty directories without -rf flag
    if (target->isDirectory && !target->children.empty()) {
        cout << "rm: cannot remove '" << name << "': Directory not empty (use rm -rf)" << endl;
        return;
    }

    deleteSubtree(target);                     // recursively free memory
    current->children.erase(it);               // remove from parent's hashmap
}

// ========================================================
// rm -rf — Force Recursive Subtree Deletion
// ========================================================
// Removes a directory and ALL its contents, no safety check.
// Time: O(S) where S = size of subtree being deleted
void FileSystem::rmrf(const string& name) {
    if (name.empty()) {
        cout << "rm: missing operand" << endl;
        return;
    }

    auto it = current->children.find(name);
    if (it == current->children.end()) {
        cout << "rm: cannot remove '" << name << "': No such file or directory" << endl;
        return;
    }

    deleteSubtree(it->second);                 // recursively free everything
    current->children.erase(it);               // remove from parent's hashmap
}

// ========================================================
// top-K — Min-Heap (Priority Queue)
// ========================================================
// Finds the K largest files using a MIN-HEAP of size K.
// Algorithm:
//   1. DFS to collect all files
//   2. Maintain a min-heap of size K
//   3. For each file: if size > heap.top(), pop and push
//   Result: heap contains K largest files
// Time: O(N log K) where N = total files
void FileSystem::topK(int k) {
    if (k <= 0) {
        cout << "top: invalid argument" << endl;
        return;
    }

    // Step 1: DFS to collect all files with their paths
    vector<pair<string, int>> allFiles;    // (path, size)
    collectFiles(current, pwd(), allFiles);

    if (allFiles.empty()) {
        cout << "No files found" << endl;
        return;
    }

    // Step 2: Min-heap of size K
    // Min-heap: smallest element on top
    // We keep only the K largest by evicting the smallest
    auto cmp = [](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second > b.second;       // min-heap: smallest on top
    };
    priority_queue<pair<string, int>, vector<pair<string, int>>, decltype(cmp)> minHeap(cmp);

    for (auto& file : allFiles) {
        minHeap.push(file);
        if ((int)minHeap.size() > k) {
            minHeap.pop();                // evict smallest → keep K largest
        }
    }

    // Step 3: Extract results (they come out smallest-first, so reverse)
    vector<pair<string, int>> topFiles;
    while (!minHeap.empty()) {
        topFiles.push_back(minHeap.top());
        minHeap.pop();
    }
    reverse(topFiles.begin(), topFiles.end());

    cout << "Top " << k << " largest files:" << endl;
    for (int i = 0; i < (int)topFiles.size(); i++) {
        cout << "  " << (i + 1) << ". " << topFiles[i].first
             << " (" << topFiles[i].second << " bytes)" << endl;
    }
}

// DFS helper to collect all files
void FileSystem::collectFiles(FileNode* node, const string& path, vector<pair<string, int>>& files) {
    if (!node->isDirectory) {
        files.push_back({path, node->size});
        return;
    }
    for (auto& pair : node->children) {
        string childPath = (path == "/") ? "/" + pair.first : path + "/" + pair.first;
        collectFiles(pair.second, childPath, files);
    }
}

// ========================================================
// tree — DFS Tree Visualization
// ========================================================
// Prints the directory tree with indentation using DFS.
// Uses prefix strings to draw tree branches.
// Time: O(N)
void FileSystem::tree() {
    cout << "." << endl;
    vector<string> names;
    for (auto& pair : current->children) {
        names.push_back(pair.first);
    }
    sort(names.begin(), names.end());

    for (int i = 0; i < (int)names.size(); i++) {
        bool isLast = (i == (int)names.size() - 1);
        printTree(current->children[names[i]], "", isLast);
    }
}

void FileSystem::printTree(FileNode* node, const string& prefix, bool isLast) {
    cout << prefix;
    cout << (isLast ? "└── " : "├── ");

    if (node->isDirectory) {
        cout << node->name << "/" << endl;
    } else {
        cout << node->name << " (" << node->size << " bytes)" << endl;
    }

    if (node->isDirectory) {
        vector<string> names;
        for (auto& pair : node->children) {
            names.push_back(pair.first);
        }
        sort(names.begin(), names.end());

        for (int i = 0; i < (int)names.size(); i++) {
            bool childIsLast = (i == (int)names.size() - 1);
            printTree(node->children[names[i]], prefix + (isLast ? "    " : "│   "), childIsLast);
        }
    }
}

// ========================================================
// cat — Display File Info
// ========================================================
void FileSystem::cat(const string& name) {
    if (name.empty()) {
        cout << "cat: missing operand" << endl;
        return;
    }
    auto it = current->children.find(name);
    if (it == current->children.end()) {
        cout << "cat: " << name << ": No such file or directory" << endl;
        return;
    }
    FileNode* node = it->second;
    if (node->isDirectory) {
        cout << "cat: " << name << ": Is a directory" << endl;
        return;
    }
    cout << "File: " << node->name << endl;
    cout << "Size: " << node->size << " bytes" << endl;
    cout << "Created: " << ctime(&node->createdAt);
}

// ========================================================
// currentPath — For the prompt
// ========================================================
string FileSystem::currentPath() {
    return pwd();
}
