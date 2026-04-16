#include "../include/staging.h"
#include <iostream>

void StagingArea::add(const std::string& filename, const std::string& blobHash) {
    stagedFiles[filename] = blobHash;
}

void StagingArea::remove(const std::string& filename) {
    stagedFiles.erase(filename);
}

void StagingArea::clear() {
    stagedFiles.clear();
}

std::map<std::string, std::string> StagingArea::getStagedFiles() const {
    return stagedFiles;
}

bool StagingArea::isEmpty() const {
    return stagedFiles.empty();
}

void StagingArea::status() const {
    if (stagedFiles.empty()) {
        std::cout << "Nothing staged for commit.\n";
        return;
    }

    std::cout << "\033[32mStaged files:\033[0m\n";
    for (const auto& entry : stagedFiles) {
        std::cout << "  \033[32m" << entry.first << "\033[0m -> blob " << entry.second << "\n";
    }
}
