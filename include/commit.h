#ifndef COMMIT_H
#define COMMIT_H

#include <string>
#include <map>

class Commit {
private:
    std::string hash;
    std::string message;
    std::string timestamp;
    std::string parentHash;
    std::map<std::string, std::string> tree;  // filename -> blob_hash

public:
    Commit();
    Commit(const std::string& message,
           const std::map<std::string, std::string>& tree,
           const std::string& parentHash);

    // Getters
    std::string getHash() const;
    std::string getMessage() const;
    std::string getTimestamp() const;
    std::string getParentHash() const;
    std::map<std::string, std::string> getTree() const;

    // Serialization (for saving/loading commit files)
    std::string serialize() const;
    static Commit deserialize(const std::string& data);

    // Display commit info (for log)
    void display() const;
};

#endif