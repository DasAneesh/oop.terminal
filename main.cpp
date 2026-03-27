#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

struct Directory;

struct Entry {
    std::string name;
    bool hidden;
    Directory* parent;

    Entry(const std::string& n) : name(n), hidden(false), parent(nullptr) {}
    virtual ~Entry() = default;

    virtual std::string display() const { return name; }
    virtual std::string type() const { return "entry"; }
    virtual void list(bool all) const {}
    virtual void cat() const { std::cout << "Not a file\n"; }
    virtual void edit(const std::string& s) { std::cout << "Not a file\n"; }
    virtual Entry* find(const std::string& n) { return nullptr; }
    virtual void add(Entry* e) {}
};

struct Directory : Entry {
    std::vector<Entry*> items;

    Directory(const std::string& n) : Entry(n) {}

    ~Directory() {
        for (auto* item : items) delete item;
    }

    std::string display() const override { return name + "/"; }
    std::string type() const override { return "dir"; }

    void list(bool all) const override {
        for (auto* item : items) {
            if (!item->hidden || all) {
                std::cout << item->display() << "\n";
            }
        }
    }

    void cat() const override { std::cout << "Is a directory\n"; }
    void edit(const std::string&) override { std::cout << "Cannot edit dir\n"; }

    Entry* find(const std::string& n) override {
        for (auto* item : items) {
            if (item->name == n) return item;
        }
        return nullptr;
    }

    void add(Entry* e) override {
        e->parent = this;
        items.push_back(e);
    }

    Entry* findRecursive(const std::string& n) {
        if (auto* found = find(n)) return found;
        for (auto* item : items) {
            if (item->type() == "dir") {
                if (auto* found = static_cast<Directory*>(item)->findRecursive(n)) {
                    return found;
                }
            }
        }
        return nullptr;
    }
};

struct SingleFile : Entry {
    std::string content;

    SingleFile(const std::string& n) : Entry(n) {}

    std::string type() const override { return "single"; }

    void cat() const override {
        std::cout << content << "\n";
    }

    void edit(const std::string& s) override {
        content = s;
    }
};

struct MultiFile : Entry {
    std::vector<std::string> lines;

    MultiFile(const std::string& n) : Entry(n) {}

    std::string type() const override { return "multi"; }

    void cat() const override {
        for (const auto& line : lines) {
            std::cout << line << "\n";
        }
    }

    void edit(const std::string& s) override {
        lines.push_back(s);
    }
};

struct Terminal {
    Directory* root;
    Directory* current;
    bool run;

    Terminal() : root(new Directory("root")), current(root), run(false) {}
    ~Terminal() { delete root; }

    std::vector<std::string> split(const std::string& s) {
        std::vector<std::string> res;
        std::stringstream ss(s);
        std::string word;
        while (ss >> word) res.push_back(word);
        return res;
    }

    std::string path() {
        std::vector<std::string> parts;
        for (auto* d = current; d; d = d->parent) {
            parts.push_back(d->name);
        }
        std::reverse(parts.begin(), parts.end());
        std::string p = "/";
        for (size_t i = 0; i < parts.size(); i++) {
            if (i) p += "/";
            p += parts[i];
        }
        return p;
    }

    void start() {
        run = true;
        std::cout << "Terminal (help for commands)\n";
        while (run) {
            std::cout << path() << " $ ";
            std::string line;
            std::getline(std::cin, line);
            exec(split(line));
        }
    }

    void exec(const std::vector<std::string>& a) {
        if (a.empty()) return;
        const std::string& cmd = a[0];

        if (cmd == "help") {
            std::cout << "Virtual Terminal Commands:\n";
            std::cout << "  help              - Show this help message\n";
            std::cout << "  exit              - Exit the terminal\n";
            std::cout << "  ls                - List files and directories\n";
            std::cout << "  ls -a             - List all files (including hidden)\n";
            std::cout << "  cd <dir>          - Change directory (.. for parent, / for root)\n";
            std::cout << "  cat <file>        - Display file contents\n";
            std::cout << "  touch <file>      - Create single-line file\n";
            std::cout << "  touch -m <file>   - Create multi-line file\n";
            std::cout << "  mkdir <dir>       - Create directory\n";
            std::cout << "  rm <entry>        - Hide file or directory (soft delete)\n";
            std::cout << "  restore <entry>   - Restore hidden file or directory\n";
            std::cout << "  mv <old> <new>     - Rename file or directory\n";
            std::cout << "  edit <file>       - Edit file content\n";
            std::cout << "\nFile types:\n";
            std::cout << "  SingleFile        - Single line content (edit replaces all)\n";
            std::cout << "  MultiFile         - Multiple lines (edit adds new line)\n";
            std::cout << "  Directory         - Container for files and directories\n";
        }
        else if (cmd == "exit") {
            run = false;
        }
        else if (cmd == "ls") {
            current->list(a.size() > 1 && a[1] == "-a");
        }
        else if (cmd == "cd" && a.size() > 1) {
            if (a[1] == "/" || a[1] == "root") current = root;
            else if (a[1] == ".." && current->parent) current = current->parent;
            else if (auto* e = current->find(a[1])) {
                if (e->type() == "dir") current = static_cast<Directory*>(e);
                else std::cout << "Not a dir\n";
            } else std::cout << "Not found\n";
        }
        else if (cmd == "cat" && a.size() > 1) {
            if (auto* e = current->find(a[1])) {
                if (e->hidden) std::cout << "Not found\n";
                else e->cat();
            } else std::cout << "Not found\n";
        }
        else if (cmd == "touch" && a.size() > 1) {
            if (a.size() > 2 && a[1] == "-m") {
                current->add(new MultiFile(a[2]));
            } else {
                current->add(new SingleFile(a[1]));
            }
        }
        else if (cmd == "mkdir" && a.size() > 1) {
            current->add(new Directory(a[1]));
        }
        else if (cmd == "rm" && a.size() > 1) {
            if (auto* e = current->find(a[1])) e->hidden = true;
            else std::cout << "Not found\n";
        }
        else if (cmd == "restore" && a.size() > 1) {
            if (auto* e = current->findRecursive(a[1])) e->hidden = false;
            else std::cout << "Not found\n";
        }
        else if (cmd == "mv" && a.size() > 2) {
            if (auto* e = current->find(a[1])) e->name = a[2];
            else std::cout << "Not found\n";
        }
        else if (cmd == "edit" && a.size() > 1) {
            if (auto* e = current->find(a[1])) {
                if (e->hidden) std::cout << "Not found\n";
                else {
                    std::cout << "Content: ";
                    std::string s;
                    std::getline(std::cin, s);
                    e->edit(s);
                }
            } else std::cout << "Not found\n";
        }
        else {
            std::cout << "Unknown command\n";
        }
    }
};

int main() {
    Terminal t;
    t.start();
    return 0;
}
