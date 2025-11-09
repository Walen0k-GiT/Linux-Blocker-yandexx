#include "Config.h"
#include <fstream>
#include <vector>
#include <algorithm>

const std::string Config::HOSTS_FILE = "/etc/hosts";
const std::string Config::BLOCKED_SITES_FILE = "data/blocked_sites.txt";
const std::string Config::YANDEX_PROCESSES_FILE = "data/yandex_processes.txt";
const std::string Config::BACKUP_FILE = "/tmp/hosts.backup";
const std::string Config::FIREFOX_POLICIES_DIR = "";
const std::string Config::FIREFOX_POLICIES_FILE = "";

std::vector<std::string> Config::getBlockedSites() {
    std::vector<std::string> sites;
    std::ifstream file(BLOCKED_SITES_FILE);
    std::string site;
    
    if (!file) {
        // Создаем файл с сайтами по умолчанию
        std::ofstream out(BLOCKED_SITES_FILE);
        std::vector<std::string> defaultSites = {
            "yandex.ru", "ya.ru", "yandex.com", "yandex.net"
        };
        for (const auto& s : defaultSites) {
            out << s << "\n";
            sites.push_back(s);
        }
        return sites;
    }
    
    while (std::getline(file, site)) {
        if (!site.empty()) {
            sites.push_back(site);
        }
    }
    
    return sites;
}

std::vector<std::string> Config::getYandexProcesses() {
    std::vector<std::string> processes;
    std::ifstream file(YANDEX_PROCESSES_FILE);
    std::string process;
    
    if (!file) {
        // Создаем файл с процессами по умолчанию
        std::ofstream out(YANDEX_PROCESSES_FILE);
        std::vector<std::string> defaultProcesses = {
            "yandex-browser", "yandex-disk", "yandex-music"
        };
        for (const auto& p : defaultProcesses) {
            out << p << "\n";
            processes.push_back(p);
        }
        return processes;
    }
    
    while (std::getline(file, process)) {
        if (!process.empty()) {
            processes.push_back(process);
        }
    }
    
    return processes;
}

void Config::saveBlockedSites(const std::vector<std::string>& sites) {
    std::ofstream file(BLOCKED_SITES_FILE);
    for (const auto& site : sites) {
        file << site << "\n";
    }
}

void Config::saveYandexProcesses(const std::vector<std::string>& processes) {
    std::ofstream file(YANDEX_PROCESSES_FILE);
    for (const auto& process : processes) {
        file << process << "\n";
    }
}