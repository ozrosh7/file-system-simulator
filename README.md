# File System Simulator

A C++ project that simulates a Unix-like file system in-memory, supporting directory navigation and file operations through a command-line interface.

## Build & Run

```bash
make
./filesim
```

## Commands

| Command | Description | DSA Used |
|---------|-------------|----------|
| `mkdir <name>` | Create a directory | N-ary tree insertion |
| `touch <name> [size]` | Create a file with optional size in bytes | Tree leaf insertion |
| `ls` | List directory contents | Children traversal |
| `ls -R` | List all contents recursively | **BFS** (queue) |
| `cd <path>` | Change directory | Hashmap lookup |
| `cd ..` | Go to parent directory | Parent pointer (stack) |
| `pwd` | Print working directory | Stack-based path reconstruction |
| `find <name>` | Search for a file or directory | **DFS** (recursive) |
| `du` | Show disk usage | **Post-order DFS** |
| `rm <name>` | Remove file or empty directory | Tree deletion |
| `rm -rf <name>` | Force remove directory and all contents | Recursive subtree deletion |
| `top <K>` | Find K largest files | **Min-heap** (priority queue) |
| `cat <name>` | Show file info | Hashmap lookup |
| `tree` | Display directory tree | DFS with indentation |

## Data Structures

- **N-ary Tree** — file system hierarchy
- **Hashmap** (`unordered_map`) — O(1) child lookup
- **Stack** (parent pointers) — `cd ..` and `pwd`
- **Min-Heap** (`priority_queue`) — top-K largest files
- **Queue** — BFS for `ls -R`

## Algorithms

- **DFS** — `find`, `tree`
- **Post-order DFS** — `du` (children before parent)
- **BFS** — `ls -R` (level-order)
- **Tree insertion/deletion** — `mkdir`, `touch`, `rm`

## Sample Session

```
/$ mkdir home
/$ cd home
/home$ mkdir documents
/home$ cd documents
/home/documents$ touch resume.pdf 4096
/home/documents$ touch notes.txt 1024
/home/documents$ cd /
/$ tree
.
└── home/
    └── documents/
        ├── notes.txt (1024 bytes)
        └── resume.pdf (4096 bytes)
/$ find resume.pdf
/home/documents/resume.pdf
/$ du
5120    / (total)
/$ top 1
Top 1 largest files:
  1. /home/documents/resume.pdf (4096 bytes)
```
