#ifndef STAGING_H
#define STAGING_H

#include <string>
#include <map>

class StagingArea {
private:
    std::map<std::string, std::string> stagedFiles;  // filename -> blob_hash

public:
    void add(const std::string& filename, const std::string& blobHash);
    void remove(const std::string& filename);
    void clear();
    std::map<std::string, std::string> getStagedFiles() const;
    bool isEmpty() const;
    void status() const;
};

#endif
