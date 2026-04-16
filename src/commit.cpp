#include "../include/commit.h"
#include "../include/hash_utils.h"
#include <ctime>
#include <sstream>
#include <iostream>

Commit::Commit()
    : hash(""), message(""), timestamp(""), parentHash("") {}

Commit::Commit(const std::string& message,
               const std::map<std::string, std::string>& tree,
               const std::string& parentHash)
    : message(message), tree(tree), parentHash(parentHash) {

    // Generate timestamp
    std::time_t now = std::time(nullptr);
    char buf[100];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    timestamp = std::string(buf);

    // Generate hash from all commit data combined
    std::string commitData = message + timestamp + parentHash;
    for (const auto& entry : tree) {
        commitData += entry.first + entry.second;
    }
    hash = hashContent(commitData);
}

// --- Getters ---

std::string Commit::getHash() const { return hash; }
std::string Commit::getMessage() const { return message; }
std::string Commit::getTimestamp() const { return timestamp; }
std::string Commit::getParentHash() const { return parentHash; }
std::map<std::string, std::string> Commit::getTree() const { return tree; }

// --- Serialization ---
// Format:
//   hash:<hash>
//   parent:<parentHash>
//   timestamp:<timestamp>
//   message:<message>
//   ---
//   <filename> <blobHash>
//   <filename> <blobHash>

std::string Commit::serialize() const {
    std::stringstream ss;
    ss << "hash:" << hash << "\n";
    ss << "parent:" << parentHash << "\n";
    ss << "timestamp:" << timestamp << "\n";
    ss << "message:" << message << "\n";
    ss << "---\n";
    for (const auto& entry : tree) {
        ss << entry.first << " " << entry.second << "\n";
    }
    return ss.str();
}

Commit Commit::deserialize(const std::string& data) {
    Commit commit;
    std::istringstream stream(data);
    std::string line;
    bool inTree = false;

    while (std::getline(stream, line)) {
        // Remove trailing carriage return if present (Windows line endings)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line == "---") {
            inTree = true;
            continue;
        }

        if (!inTree) {
            if (line.substr(0, 5) == "hash:")
                commit.hash = line.substr(5);
            else if (line.substr(0, 7) == "parent:")
                commit.parentHash = line.substr(7);
            else if (line.substr(0, 10) == "timestamp:")
                commit.timestamp = line.substr(10);
            else if (line.substr(0, 8) == "message:")
                commit.message = line.substr(8);
        } else {
            // Tree entry: "filename blobhash"
            std::size_t spacePos = line.find(' ');
            if (spacePos != std::string::npos) {
                std::string filename = line.substr(0, spacePos);
                std::string blobHash = line.substr(spacePos + 1);
                commit.tree[filename] = blobHash;
            }
        }
    }

    return commit;
}

void Commit::display() const {
    std::cout << "\033[33mcommit " << hash << "\033[0m\n";
    std::cout << "Date:   " << timestamp << "\n";
    if (!parentHash.empty()) {
        std::cout << "Parent: " << parentHash << "\n";
    }
    std::cout << "\n    " << message << "\n\n";
}
