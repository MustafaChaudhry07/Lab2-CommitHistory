#ifndef COMMITHISTORYY_H
#define COMMITHISTORYY_H

#include <string>
#include <iostream>

struct Commit {
    int hash;
    std::string message;
    Commit* next;

    Commit(int h, const std::string& msg) : hash(h), message(msg), next(nullptr) {}
};

class CommitHistory {
private:
    Commit* head;

public:
    CommitHistory() : head(nullptr) {}

    void commit(const std::string& message); // append at end
    void log() const; // print all with arrows
    void reset(); // delete last node
    static CommitHistory merge(const CommitHistory& branch1,
                               const CommitHistory& branch2); // new list = b1 + b2

    void gitShow(int hash) const; // find by hash

    ~CommitHistory();
};

#endif
