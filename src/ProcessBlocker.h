#ifndef PROCESS_BLOCKER_H
#define PROCESS_BLOCKER_H

#include <string>
#include <vector>

class ProcessBlocker {
public:
    static bool killYandexProcesses();
    static bool isYandexProcessRunning();
    static bool createSystemdService();
    static bool removeSystemdService();
    static bool blockYandexLaunchers();
    
private:
    static bool killProcessByName(const std::string& processName);
    static bool isProcessRunning(const std::string& processName);
    static bool createDesktopEntry(const std::string& appName, const std::string& execPath);
};

#endif