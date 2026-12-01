#pragma once
#include <string>
#include <vector>

class SaveFile {
    private:
        int idsFormat = 1;
        std::string name;
        std::vector<std::string> contents;

        bool validFile() const;
        unsigned int getPosFromName(const std::string nam) const;
        std::string getName(const unsigned int pos) const;
        std::vector<std::string> nameToContents(const std::string nam) const;
        bool saveNameExists(const std::string nam) const;
        bool fileNameExists(const std::string fileName) const;
        void throwsOutOfBounds(const unsigned int pos) const;
    public:
        SaveFile(const std::string nam);
        bool getIgnoreRestrictions(const unsigned int pos) const;
        std::string getIdleSave(const unsigned int pos) const;
        void newFile(const std::string fileName);
        void changeCurrentFile(const std::string nam);
        void changeFileName(const std::string newNam);
        void newSave(std::string nam, const bool ignoreRestrictions, const std::string save);
        void copySave(const unsigned int pos, const std::string nam);
        void changeSaveName(const unsigned int pos, const std::string nam);
        void moveSave(const unsigned int toMove, unsigned int dest);
        std::string displayFile() const;
        void save() const;
};
