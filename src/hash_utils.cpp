#include "../include/hash_utils.h"

// Core hashing function — takes raw content string, returns hex hash
std::string hashContent(const std::string& content) {
    // Use std::hash to generate a numeric hash
    std::size_t hashValue = std::hash<std::string>{}(content);

    // Convert the numeric hash to a hex string
    std::stringstream ss;
    ss << std::hex << hashValue;
    return ss.str();
}

// Convenience wrapper — reads a file then hashes its content
std::string hashFile(const std::string& file_path) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        return "";  // Return empty string if file can't be opened
    }

    // Read the entire file content into a string
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    // Hash the file's content
    return hashContent(buffer.str());
}
