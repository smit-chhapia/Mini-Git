#ifndef REPO_H
#define REPO_H

#include "blob_store.h"
#include "timeline.h"
#include "staging.h"
#include "commit.h"
#include <string>

class Repo {
private:
    std::string storagePath;
    BlobStore blobStore;
    Timeline timeline;
    StagingArea staging;
    std::string headHash;

    // Persistence helpers
    void saveCommitToDisk(const Commit& commit);
    Commit loadCommitFromDisk(const std::string& hash);
    void updateHead(const std::string& hash);
    std::string readHead();
    void loadHistory();

public:
    Repo(const std::string& path = "storage");
    void init();
    void add(const std::string& filename);
    void commit(const std::string& message);
    void log();
    void status();
    void checkout(const std::string& commitHash);
};

#endif