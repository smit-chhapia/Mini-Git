#include "../include/blob_store.h"
#include "../include/hash_utils.h"
#include <fstream>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;

BlobStore::BlobStore() : objectsPath("") {}

BlobStore::BlobStore(const std::string& storagePath)
    : objectsPath(storagePath + "/objects") {}

void BlobStore::init() {
    fs::create_directories(objectsPath);
}

std::string BlobStore::storeBlob(const std::string& content) {
    std::string hash = hashContent(content);

    // Only write if blob doesn't already exist (deduplication)
    if (!blobExists(hash)) {
        std::string filePath = objectsPath + "/" + hash;
        std::ofstream file(filePath);
        file << content;
        file.close();
    }

    return hash;
}

std::string BlobStore::readBlob(const std::string& hash) {
    std::string filePath = objectsPath + "/" + hash;
    std::ifstream file(filePath);

    if (!file.is_open()) {
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
}

bool BlobStore::blobExists(const std::string& hash) {
    return fs::exists(objectsPath + "/" + hash);
}
