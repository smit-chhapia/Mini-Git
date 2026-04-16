#ifndef HASH_UTILS_H
#define HASH_UTILS_H

#include <string>
#include <functional>
#include <fstream>
#include <sstream>

std::string hashContent(const std::string& content);
std::string hashFile(const std::string& file_path);

#endif
