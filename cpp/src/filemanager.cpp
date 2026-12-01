#include "filemanager.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace {

const std::string path = "/mnotes";

std::string storageDirectory() {
#ifdef __EMSCRIPTEN__
    return "";
#else
    if (auto home = std::getenv("HOME")) {
        return home;
    }
    return ".";
#endif
}

} // namespace

namespace FileManager {

bool save(const std::string &filename, const std::string &data) {
    if (!checkDirectory()) {
        return false;
    }

    std::ofstream file(storageDirectory() + path + "/" + filename);
    if (!file) {
        std::cerr << "could not write " << filename << std::endl;
        return false;
    }

    file << data;

    return true;
}

bool checkDirectory() {
    auto dir = std::filesystem::path(storageDirectory() + path);
    std::error_code error;
    if (std::filesystem::is_directory(dir, error)) {
        return true;
    }
    else {
        return std::filesystem::create_directory(dir, error);
    }
}

bool load(const std::string &filename, std::string &result) {
    std::ifstream file(storageDirectory() + path + "/" + filename);
    if (!file) {
        std::cerr << "could not read " << filename << std::endl;
        return false;
    }

    result.clear();
    std::string line;
    while (std::getline(file, line)) {
        result += line + "\n";
    }
    return true;
}

} // namespace FileManager
