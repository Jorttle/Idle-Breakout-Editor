#include "SaveFile.hpp"
#include <fstream>
#include <filesystem>
#include <vector>
#include <string>
#include "../include/invalid_ids_format.hpp"

/* Non-SaveFile functions */
/* Removes whitespace at the ends and truncates in between whitespace to one space. */
void removeWhitespace(std::string& str) {
    /* Removes whitespace at each end */
    while(!str.empty() && (str.at(0) == ' ' || str.at(0) == '\t')) {
        str.erase(0);
    }
    while(!str.empty() && (str.back() == ' ' || str.back() == '\t')) {
        str.pop_back();
    }
    if(str.empty()) {return;}
    /*        for loop uses i + 1 < str.size() because it compares the current character to the next in the string */
    for(unsigned int i = 0; i + 1 < str.size(); ++i) {
        char currentChar = str.at(i);
        char nextChar = str.at(i + 1);
        if(currentChar == ' ' && (nextChar == ' ' || nextChar == '\t')) {
            str.erase(i + 1);
            /* Decrement i to stay at same position in string */
            --i;
        }
        else if(currentChar == '\t') {
            str.erase(i);
        }
    }
}
/*
    Some notes.
    This program will only see files that are in the same directory as the program.
    Putting in something like ./someFolder/myFile.ids MIGHT work, but it is not supported.
    Many of these functions assume the file has been validated using validFile().
    validFile() is run in the constructor when opening a file.
*/

/* Private Functions */
bool SaveFile::validFile() const {
    /* TO DO */
}
/* Gives the index of the save given the save name. Throws std::invalid_argument if no such name exists. */
unsigned int SaveFile::getPosFromName(const std::string nam) const {
    for(unsigned int save = 1; save < contents.size(); ++save) {
        if(getName(save) == nam) {
            return save;
        }
    }
    throw std::invalid_argument("There is no save with that name.");
}
/* Returns the name of save on a given line. */
std::string SaveFile::getName(const unsigned int pos) const {
    throwsOutOfBounds(pos);
    std::string line = contents.at(pos);
    std::string retStr = "";
    for(unsigned int i = 1 /* Assumes line starts with a " character. */; i < line.size(); i++) {
        char current = line.at(i);
        if(current == '"') {
            return retStr;
        }
        retStr += current;
    }
    throw std::runtime_error("Something went wrong in SaveFile::getName().");
}
/* Returns the name of a save given the position. Assumes that a file called nam exists. */
std::vector<std::string> SaveFile::nameToContents(const std::string nam) const {
    std::ifstream file = std::ifstream(nam);
    std::vector<std::string> retVect = {};
    std::string line = "";
    while(std::getline(file, line)) {
        retVect.push_back(line);
    }
    return retVect;
}
/* Returns true if the save name exists */
bool SaveFile::saveNameExists(const std::string nam) const {
    for(unsigned int save = 1; save < contents.size(); ++save) {
        if(getName(save) == nam) {
            return true;
        }
    }
    return false;
}
/* Returns true if the file name exists */
bool SaveFile::fileNameExists(const std::string fileName) const {
    std::filesystem::path p = fileName;
    return std::filesystem::exists(p);
}
/* Throws out_of_bounds exception if pos is not the position of a save in contents */
void SaveFile::throwsOutOfBounds(const unsigned int pos) const {
    if(pos < 1 || pos >= contents.size()) {
        throw std::out_of_range("No such save at position " + std::to_string(pos) + ".");
    }
}

/* Public Functions */
/* Constructor. If nam is a file, it tries to open the file. If not, it creates a new file with the name given by nam */
SaveFile::SaveFile(const std::string nam) : name(nam) {
    if(fileNameExists(nam)) {
        /* File exists. nameToContents deals with errors such as invalid_ids_format */
        nameToContents(nam);
    }
    else {
        /* newFile() automatically sets the new file to the current file, so contents is filled. */
        newFile(nam);
    }
}
/* Returns the value of ignoreRestrictions of a given save */
bool SaveFile::getIgnoreRestrictions(const unsigned int pos) const {
    throwsOutOfBounds(pos);
    for(unsigned int i = 1; i < contents.at(pos).size(); ++i) {
        char currentChar = contents.at(pos).at(i);
        if(currentChar == '"') {
            return static_cast<int>(contents.at(pos).at(i + 2));
        }
    }
    /* Shouldn't ever reach this */
    throw std::runtime_error("Something went wrong in SaveFile::getIgnoreRestrictions()");
}
/* Returns the un-encoded IdleSave of a given save */
std::string SaveFile::getIdleSave(const unsigned int pos) const {
    throwsOutOfBounds(pos);
    for(unsigned int i = 1; i < contents.at(pos).size(); ++i) {
        char currentChar = contents.at(pos).at(i);
        if(currentChar == '"') {
            return contents.at(pos).substr(i + 4);
        }
    }
    throw std::runtime_error("Something went wrong in SaveFile::getIdleSave()");
}
/* Creates a new file with the given fileName and sets it as the new file. Assumes the file doesn't exist. */
void SaveFile::newFile(const std::string fileName) {
    if(fileNameExists(fileName)) {
        throw std::invalid_argument("That file already exists.");
    }
    std::fstream f = std::fstream(fileName + ".ids", std::ios::in | std::ios::out | std::ios::trunc);
    f << "1\n"; /* Version 1 file format */
    contents.clear();
    contents.push_back("1");
    name = fileName;
}
/* Changes the current file. */
void SaveFile::changeCurrentFile(const std::string nam) {
    if(!fileNameExists(nam)) {
        throw std::invalid_argument("There is no file named \"" + nam + "\".");
    }
    std::vector<std::string> oldContents = contents;
    contents = nameToContents(nam);
    if(!validFile()) {
        contents = oldContents;
        throw invalid_ids_format("The given file isn't an IDS version 1 file.");
    }
    name = nam;
    /* If all goes well then the current file is updated to the new file. If not, contents and name are unchanged. */
}
/* Changes the file name of the current file */
void SaveFile::changeFileName(const std::string newNam) {
    if(fileNameExists(newNam)) {
        throw std::invalid_argument("That file already exists!");
    }
    std::filesystem::path oldPath = name;
    std::filesystem::path newPath = newNam;
    std::filesystem::rename(oldPath, newPath);
    name = newNam;
}
/* Creates new save in the current file */
void SaveFile::newSave(std::string nam, const bool ignoreRestrictions, const std::string save) {
    removeWhitespace(nam);
    if(nam.size() == 0) {
        throw std::invalid_argument("Save name must have at least one non-whitespace character.");
    }
    /* TO DO: Add function to validate IdleSave */
    std::ofstream file = std::ofstream(name);
    std::string newSaveData = '"' + nam + "\" " + std::to_string(static_cast<int>(ignoreRestrictions)) + ' ' + save + "\n";
    file << newSaveData;
    contents.push_back(newSaveData);
}
/* Makes a new save with parameter "nam" as the name and "pos" as the position to copy the contents from. */
void SaveFile::copySave(const unsigned int pos, const std::string nam) {
    throwsOutOfBounds(pos);
    if(saveNameExists(nam)) {
        throw std::invalid_argument("That save name already exists.");
    }
    newSave(nam, getIgnoreRestrictions(pos), getIdleSave(pos));
}
/* Changes save name. Name cannot have " in it. */
void SaveFile::changeSaveName(const unsigned int pos, const std::string nam) {
    throwsOutOfBounds(pos);
    for(unsigned int i = 1; i < contents.at(pos).size(); ++i) {
        if(contents.at(pos).at(i) == '"') {
            contents[pos].erase(1, i - 1);
            contents[pos].insert(1, nam);
            return;
        }
    }
}
/* Moves a save by taking it from toMove and inserting it to dest. Does not overwrite any saves, just shuffles around. */
void SaveFile::moveSave(const unsigned int toMove, unsigned int dest) {
    throwsOutOfBounds(toMove);
    if(toMove == dest) {return;}
    if(dest >= contents.size()) {
        dest = contents.size() - 1;
    }
    std::string movingString = contents.at(toMove);
    contents.erase(contents.begin() + toMove);
    contents.insert(contents.begin() + dest, movingString);
}
/* Returns a string of the names of each save of the in-memory file */
std::string SaveFile::displayFile() const {
    std::string retStr = "";
    for(unsigned int i = 1; i < contents.size(); ++i) {
        retStr += std::to_string(i) + ". " + getName(i) + "\n";
    }
    return retStr;
}
/* Saves SaveFile contents to the file */
void SaveFile::save() const {
    std::ofstream file(name, std::ios::trunc);
    for(unsigned int i = 0; i < contents.size(); ++i) {
        file << contents.at(i) << "\n";
    }
}
