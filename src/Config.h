#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <vector>

class Config {
public:
    // Файлы системы
    static const std::string HOSTS_FILE;
    static const std::string BACKUP_FILE;
    
    // Наши конфиги
    static const std::string BLOCKED_SITES_FILE;
    static const std::string YANDEX_PROCESSES_FILE;
    static const std::string FIREFOX_POLICIES_DIR;
    static const std::string FIREFOX_POLICIES_FILE;
    
    // Получение данных
    static std::vector<std::string> getBlockedSites();
    static std::vector<std::string> getYandexProcesses();
    static void saveBlockedSites(const std::vector<std::string>& sites);
    static void saveYandexProcesses(const std::vector<std::string>& processes);
};

#endif