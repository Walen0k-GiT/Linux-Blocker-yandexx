#include "ProcessBlocker.h"
#include "Config.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <sys/stat.h>

bool ProcessBlocker::killProcessByName(const std::string& processName) {
    std::string command = "pkill -9 " + processName + " 2>/dev/null";
    int result = system(command.c_str());
    
    if (result == 0) {
        std::cout << "Процесс " << processName << " убит!\n";
        return true;
    }
    return false;
}

bool ProcessBlocker::isProcessRunning(const std::string& processName) {
    std::string command = "pgrep " + processName + " >/dev/null";
    return system(command.c_str()) == 0;
}

bool ProcessBlocker::killYandexProcesses() {
    auto processes = Config::getYandexProcesses();
    bool killedAny = false;
    
    std::cout << "Поиск процессов Яндекс...\n";
    
    for (const auto& process : processes) {
        if (isProcessRunning(process)) {
            std::cout << "Найден процесс: " << process << "\n";
            if (killProcessByName(process)) {
                killedAny = true;
            }
        }
    }
    
    // Дополнительные процессы Яндекс
    std::vector<std::string> extraProcesses = {
        "yandex", "yandex-browser", "yandex-disk", 
        "yandex-music", "yandex-launcher"
    };
    
    for (const auto& process : extraProcesses) {
        if (isProcessRunning(process)) {
            std::cout << "Найден процесс: " << process << "\n";
            if (killProcessByName(process)) {
                killedAny = true;
            }
        }
    }
    
    if (!killedAny) {
        std::cout << "Процессы Яндекс не найдены ✅\n";
    }
    
    return killedAny;
}

bool ProcessBlocker::isYandexProcessRunning() {
    auto processes = Config::getYandexProcesses();
    
    for (const auto& process : processes) {
        if (isProcessRunning(process)) {
            return true;
        }
    }
    
    // Проверяем дополнительные процессы
    std::vector<std::string> extraProcesses = {
        "yandex", "yandex-browser", "yandex-disk"
    };
    
    for (const auto& process : extraProcesses) {
        if (isProcessRunning(process)) {
            return true;
        }
    }
    
    return false;
}

bool ProcessBlocker::createSystemdService() {
    std::ofstream file("/etc/systemd/system/yandex-blocker.service");
    
    if (!file) {
        std::cerr << "Не удалось создать systemd сервис (нужны права root)\n";
        return false;
    }
    
    file << "[Unit]\n";
    file << "Description=Yandex Blocker Service\n";
    file << "After=network.target\n\n";
    
    file << "[Service]\n";
    file << "Type=simple\n";
    file << "ExecStart=/usr/local/bin/yandex_blocker --daemon\n";
    file << "Restart=always\n";
    file << "RestartSec=5\n\n";
    
    file << "[Install]\n";
    file << "WantedBy=multi-user.target\n";
    
    file.close();
    
    system("systemctl daemon-reload");
    system("systemctl enable yandex-blocker.service");
    
    std::cout << "Systemd сервис создан!\n";
    return true;
}

bool ProcessBlocker::removeSystemdService() {
    system("systemctl stop yandex-blocker.service");
    system("systemctl disable yandex-blocker.service");
    system("rm -f /etc/systemd/system/yandex-blocker.service");
    system("systemctl daemon-reload");
    
    std::cout << "Systemd сервис удален!\n";
    return true;
}