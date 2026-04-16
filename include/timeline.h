#ifndef TIMELINE_H
#define TIMELINE_H

#include <list>
#include "commit.h"

class Timeline {
private:
    std::list<Commit> history;
    int commitCount;

public:
    Timeline();
    void addCommit(const Commit& commit);
    Commit getLatestCommit() const;
    void log() const;
    int getCommitCount() const;
    bool isEmpty() const;
    Commit findCommit(const std::string& hash) const;
};

#endif