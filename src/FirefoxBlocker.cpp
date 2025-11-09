#include "FirefoxBlocker.h"
#include "Config.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <sys/stat.h>
#include <unistd.h>
#include <pwd.h>

bool FirefoxBlocker::createPoliciesJSON() {
    std::string policiesDir = std::string(getenv("HOME")) + "/.mozilla/firefox/";
    std::string policiesFile = policiesDir + "policies.json";
    
    // Создаем директорию если нет
    system(("mkdir -p " + policiesDir).c_str());
    
    std::ofstream file(policiesFile);
    if (!file) return false;
    
    file << R"({
    "policies": {
        "BlockAboutAddons": false,
        "BlockAboutConfig": false,
        "BlockAboutSupport": false,
        "WebsiteFilter": {
            "Block": [
                "*://*.yandex.ru/*",
                "*://*.ya.ru/*", 
                "*://*.yandex.com/*",
                "*://*.yandex.net/*",
                "*://*.yastatic.net/*",
                "*://*.yandex.st/*"
            ]
        },
        "Extensions": {
            "Install": [],
            "Uninstall": [
                "yandex@search.msn.com"
            ]
        }
    }
})";
    
    file.close();
    return true;
}

bool FirefoxBlocker::createUserChromeCSS() {
    std::string profilePath = getFirefoxProfilePath();
    if (profilePath.empty()) return false;
    
    std::string chromeDir = profilePath + "/chrome";
    std::string userChromeFile = chromeDir + "/userChrome.css";
    
    system(("mkdir -p " + chromeDir).c_str());
    
    std::ofstream file(userChromeFile);
    if (!file) return false;
    
    // Блокируем элементы Яндекс в интерфейсе
    file << R"(
/* Block Yandex elements */
[a*="yandex"], [href*="yandex"], [class*="yandex"] {
    display: none !important;
}

/* Hide Yandex search engines */
#search-one-offs [class*="yandex"] {
    display: none !important;
}
)";
    
    file.close();
    return true;
}

std::string FirefoxBlocker::getFirefoxProfilePath() {
    std::string home = getenv("HOME");
    std::string profilesIni = home + "/.mozilla/firefox/profiles.ini";
    
    std::ifstream file(profilesIni);
    if (!file) return "";
    
    std::string line;
    std::string path;
    
    while (std::getline(file, line)) {
        if (line.find("Path=") == 0) {
            path = line.substr(5);
            if (path.find("default") != std::string::npos) {
                return home + "/.mozilla/firefox/" + path;
            }
        }
    }
    
    return "";
}

bool FirefoxBlocker::blockYandexInFirefox() {
    std::cout << "Блокируем Яндекс в Firefox...\n";
    
    if (!createPoliciesJSON()) {
        std::cerr << "Ошибка создания policies.json\n";
        return false;
    }
    
    if (!createUserChromeCSS()) {
        std::cerr << "Ошибка создания userChrome.css\n";
        return false;
    }
    
    // Добавляем Яндекс в заблокированные сайты
    system("echo 'about:addons?type=extension' >> ~/.mozilla/firefox/blocked_sites.txt");
    
    std::cout << "Firefox настроен для блокировки Яндекс!\n";
    return true;
}

bool FirefoxBlocker::isYandexBlockedInFirefox() {
    std::string policiesFile = std::string(getenv("HOME")) + "/.mozilla/firefox/policies.json";
    std::ifstream file(policiesFile);
    
    if (!file) return false;
    
    std::string content((std::istreambuf_iterator<char>(file)), 
                       std::istreambuf_iterator<char>());
    
    return content.find("yandex") != std::string::npos;
}