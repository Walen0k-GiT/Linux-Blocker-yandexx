#include "Blocker.h"
#include "Config.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <sys/stat.h>

bool Blocker::createBackup() {
    std::ifstream src(Config::HOSTS_FILE, std::ios::binary);
    std::ofstream dst(Config::BACKUP_FILE, std::ios::binary);
    
    if (!src || !dst) return false;
    
    dst << src.rdbuf();
    return true;
}

std::vector<std::string> Blocker::readHostsFile() {
    std::vector<std::string> lines;
    std::ifstream file(Config::HOSTS_FILE);
    std::string line;
    
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    
    return lines;
}

bool Blocker::writeHostsFile(const std::vector<std::string>& lines) {
    std::ofstream file(Config::HOSTS_FILE);
    if (!file) return false;
    
    for (const auto& line : lines) {
        file << line << "\n";
    }
    
    return true;
}

std::string Blocker::generateBlockLine(const std::string& site) {
    return "127.0.0.1\t" + site + "\t# blocked_by_cpp_blocker";
}

bool Blocker::blockSite(const std::string& site) {
    if (!createBackup()) {
        std::cerr << "Ошибка создания бэкапа!\n";
        return false;
    }
    
    auto lines = readHostsFile();
    std::string blockLine = generateBlockLine(site);
    
    // Проверяем, не заблокирован ли уже сайт
    if (std::find(lines.begin(), lines.end(), blockLine) != lines.end()) {
        std::cout << "Сайт " << site << " уже заблокирован\n";
        return true;
    }
    
    lines.push_back(blockLine);
    
    if (!writeHostsFile(lines)) {
        std::cerr << "Ошибка записи в hosts файл!\n";
        return false;
    }
    
    std::cout << "Сайт " << site << " успешно заблокирован!\n";
    return true;
}

bool Blocker::unblockSite(const std::string& site) {
    auto lines = readHostsFile();
    std::string targetLine = generateBlockLine(site);
    
    auto it = std::remove_if(lines.begin(), lines.end(),
        [&targetLine](const std::string& line) {
            return line == targetLine;
        });
    
    if (it != lines.end()) {
        lines.erase(it, lines.end());
        if (!writeHostsFile(lines)) {
            std::cerr << "Ошибка записи в hosts файл!\n";
            return false;
        }
        std::cout << "Сайт " << site << " разблокирован!\n";
        return true;
    }
    
    std::cout << "Сайт " << site << " не был заблокирован\n";
    return false;
}

bool Blocker::isSiteBlocked(const std::string& site) {
    auto lines = readHostsFile();
    std::string targetLine = generateBlockLine(site);
    
    return std::find(lines.begin(), lines.end(), targetLine) != lines.end();
}

void Blocker::applyBlocking() {
    auto sites = Config::getBlockedSites();
    for (const auto& site : sites) {
        blockSite(site);
    }
}

void Blocker::restoreBackup() {
    std::ifstream src(Config::BACKUP_FILE, std::ios::binary);
    std::ofstream dst(Config::HOSTS_FILE, std::ios::binary);
    
    if (src && dst) {
        dst << src.rdbuf();
        std::cout << "Бэкап восстановлен!\n";
    } else {
        std::cerr << "Ошибка восстановления бэкапа!\n";
    }
}