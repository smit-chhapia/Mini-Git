#include "../include/timeline.h"
#include <iostream>

Timeline::Timeline() : commitCount(0) {}

void Timeline::addCommit(const Commit& commit) {
    history.push_back(commit);
    commitCount++;
}

Commit Timeline::getLatestCommit() const {
    if (history.empty()) {
        return Commit();
    }
    return history.back();
}

void Timeline::log() const {
    if (history.empty()) {
        std::cout << "No commits yet.\n";
        return;
    }

    // Print from newest to oldest
    for (auto it = history.rbegin(); it != history.rend(); ++it) {
        it->display();
    }
}

int Timeline::getCommitCount() const {
    return commitCount;
}

bool Timeline::isEmpty() const {
    return history.empty();
}

Commit Timeline::findCommit(const std::string& hash) const {
    for (const auto& commit : history) {
        if (commit.getHash() == hash) {
            return commit;
        }
    }
    return Commit();  // Return empty commit if not found
}
