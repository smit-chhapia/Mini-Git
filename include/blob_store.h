#ifndef BLOB_STORE_H
#define BLOB_STORE_H

#include <string>

class BlobStore {
private:
    std::string objectsPath;

public:
    BlobStore();
    BlobStore(const std::string& storagePath);
    void init();
    std::string storeBlob(const std::string& content);
    std::string readBlob(const std::string& hash);
    bool blobExists(const std::string& hash);
};

#endif
