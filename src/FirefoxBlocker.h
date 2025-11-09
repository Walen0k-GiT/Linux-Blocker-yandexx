#ifndef FIREFOX_BLOCKER_H
#define FIREFOX_BLOCKER_H

#include <string>
#include <vector>

class FirefoxBlocker {
public:
    static bool blockYandexInFirefox();
    static bool unblockYandexInFirefox();
    static bool isYandexBlockedInFirefox();
    
private:
    static bool createPoliciesJSON();
    static bool createUserChromeCSS();
    static std::string getFirefoxProfilePath();
    static bool backupFirefoxConfig();
};

#endif