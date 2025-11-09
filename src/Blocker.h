#ifndef BLOCKER_H
#define BLOCKER_H

#include <vector>
#include <string>

class Blocker {
public:
    static bool blockSite(const std::string& site);
    static bool unblockSite(const std::string& site);
    static bool isSiteBlocked(const std::string& site);
    static void applyBlocking();
    static void restoreBackup();
    
private:
    static bool createBackup();
    static std::vector<std::string> readHostsFile();
    static bool writeHostsFile(const std::vector<std::string>& lines);
    static std::string generateBlockLine(const std::string& site);
};

#endif