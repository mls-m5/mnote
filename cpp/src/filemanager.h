#pragma once

#include <string>

// FileManager.java: text files in the folder "mnotes". On Android it was on
// the external storage; here it is in the home folder (on the web in the
// browser's memory, gone when the page is closed).
namespace FileManager {

// Writes the data to mnotes/filename, making the folder if needed. False on
// failure.
bool save(const std::string &filename, const std::string &data);

// Makes the folder if it does not exist. False if it could not be made.
bool checkDirectory();

// The text of mnotes/filename, every line ending with a newline. False if
// it could not be read.
bool load(const std::string &filename, std::string &result);

} // namespace FileManager
