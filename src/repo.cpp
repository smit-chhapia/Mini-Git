#include "../include/repo.h"
#include "../include/hash_utils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <list>

namespace fs = std::filesystem;

Repo::Repo(const std::string& path)
    : storagePath(path), blobStore(path), headHash("") {}

void Repo::init() {
    // Create directory structure: storage/objects/ and storage/commits/
    fs::create_directories(storagePath + "/objects");
    fs::create_directories(storagePath + "/commits");

    blobStore.init();

    // Create HEAD file if it doesn't exist
    std::string headPath = storagePath + "/HEAD";
    if (!fs::exists(headPath)) {
        std::ofstream headFile(headPath);
        headFile << "";
        headFile.close();
        std::cout << "Initialized empty Mini-Git repository in "
                  << fs::absolute(storagePath) << "\n";
    } else {
        // Repository already exists — reload commit history
        loadHistory();
        std::cout << "Loaded existing Mini-Git repository ("
                  << timeline.getCommitCount() << " commits)\n";
    }
}

void Repo::add(const std::string& filename) {
    // Check if file exists
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error: File '" << filename << "' not found.\n";
        return;
    }

    // Read file content
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    std::string content = buffer.str();

    // Store as blob in storage/objects/<hash>
    std::string blobHash = blobStore.storeBlob(content);

    // Add to staging area
    staging.add(filename, blobHash);

    std::cout << "Staged: " << filename << " -> blob " << blobHash << "\n";
}

void Repo::commit(const std::string& message) {
    if (staging.isEmpty()) {
        std::cout << "Nothing to commit. Use 'add' to stage files.\n";
        return;
    }

    // Build commit from staged files
    std::string parentHash = headHash;
    Commit newCommit(message, staging.getStagedFiles(), parentHash);

    // Persist: save commit file to storage/commits/<hash>
    saveCommitToDisk(newCommit);

    // Update HEAD to point to new commit
    updateHead(newCommit.getHash());
    headHash = newCommit.getHash();

    // Add to in-memory timeline
    timeline.addCommit(newCommit);

    // Clear staging area
    staging.clear();

    std::cout << "[\033[33m" << newCommit.getHash() << "\033[0m] "
              << message << "\n";
}

void Repo::log() {
    timeline.log();
}

void Repo::status() {
    staging.status();
}

void Repo::checkout(const std::string& commitHash) {
    // Find commit in memory first, then try disk
    Commit target = timeline.findCommit(commitHash);

    if (target.getHash().empty()) {
        target = loadCommitFromDisk(commitHash);
        if (target.getHash().empty()) {
            std::cout << "Error: Commit '" << commitHash << "' not found.\n";
            return;
        }
    }

    // Restore every file in the commit's tree
    std::map<std::string, std::string> tree = target.getTree();
    for (const auto& entry : tree) {
        std::string content = blobStore.readBlob(entry.second);
        std::ofstream file(entry.first);
        file << content;
        file.close();
        std::cout << "Restored: " << entry.first << "\n";
    }

    headHash = commitHash;
    updateHead(headHash);
    std::cout << "HEAD is now at " << commitHash << "\n";
}

// ========== Private Helpers ==========

void Repo::saveCommitToDisk(const Commit& commit) {
    std::string path = storagePath + "/commits/" + commit.getHash();
    std::ofstream file(path);
    file << commit.serialize();
    file.close();
}

Commit Repo::loadCommitFromDisk(const std::string& hash) {
    std::string path = storagePath + "/commits/" + hash;
    std::ifstream file(path);

    if (!file.is_open()) {
        return Commit();
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return Commit::deserialize(buffer.str());
}

void Repo::updateHead(const std::string& hash) {
    std::ofstream file(storagePath + "/HEAD");
    file << hash;
    file.close();
}

std::string Repo::readHead() {
    std::ifstream file(storagePath + "/HEAD");
    if (!file.is_open()) return "";

    std::string hash;
    std::getline(file, hash);
    file.close();
    return hash;
}

void Repo::loadHistory() {
    headHash = readHead();
    if (headHash.empty()) return;

    // Walk the commit chain from HEAD backwards via parentHash
    std::string currentHash = headHash;
    std::list<Commit> commits;

    while (!currentHash.empty()) {
        Commit c = loadCommitFromDisk(currentHash);
        if (c.getHash().empty()) break;
        commits.push_front(c);  // Oldest first
        currentHash = c.getParentHash();
    }

    // Rebuild timeline in chronological order
    for (const auto& c : commits) {
        timeline.addCommit(c);
    }
}