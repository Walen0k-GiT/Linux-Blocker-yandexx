#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include "Blocker.h"
#include "ProcessBlocker.h"
#include "FirefoxBlocker.h"
#include "Config.h"

void printMenu() {
    std::cout << "\n=== YANDEX COMPLETE BLOCKER ===\n";
    std::cout << "1. 💀 Полная блокировка Яндекс (все методы)\n";
    std::cout << "2. 🌐 Блокировать только сайты Яндекс\n";
    std::cout << "3. 🔥 Убить процессы Яндекс\n";
    std::cout << "4. 🦊 Настроить Firefox против Яндекс\n";
    std::cout << "5. 📊 Статус блокировки\n";
    std::cout << "6. 🗑️ Удалить все блокировки\n";
    std::cout << "7. ⚙️ Установить как системный сервис\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите опцию: ";
}

void completeBlock() {
    std::cout << "🚀 Запускаем полную блокировку Яндекс...\n\n";
    
    // 1. Блокируем сайты
    std::cout << "1. Блокируем сайты Яндекс...\n";
    std::vector<std::string> yandexSites = {
        "yandex.ru", "ya.ru", "yandex.com", "yandex.net", 
        "yastatic.net", "yandex.st", "kinopoisk.ru"
    };
    
    for (const auto& site : yandexSites) {
        Blocker::blockSite(site);
    }
    Config::saveBlockedSites(yandexSites);
    
    // 2. Убиваем процессы
    std::cout << "2. Убиваем процессы Яндекс...\n";
    ProcessBlocker::killYandexProcesses();
    
    // 3. Блокируем в Firefox
    std::cout << "3. Настраиваем Firefox...\n";
    FirefoxBlocker::blockYandexInFirefox();
    
    std::cout << "\n✅ Полная блокировка завершена! Яндекс - не работает!\n";
}

void blockSitesOnly() {
    std::cout << "Блокируем только сайты Яндекс...\n";
    std::vector<std::string> yandexSites = {
        "yandex.ru", "ya.ru", "yandex.com", "yandex.net", 
        "yastatic.net", "yandex.st", "kinopoisk.ru"
    };
    
    for (const auto& site : yandexSites) {
        Blocker::blockSite(site);
    }
    Config::saveBlockedSites(yandexSites);
    std::cout << "Сайты Яндекс заблокированы! 🌐\n";
}

void showStatus() {
    std::cout << "\n=== СТАТУС БЛОКИРОВКИ ===\n";
    
    // Статус блокировки сайтов
    bool sitesBlocked = Blocker::isSiteBlocked("yandex.ru");
    std::cout << "Сайты Яндекс: " << (sitesBlocked ? "🚫 ЗАБЛОКИРОВАНЫ" : "✅ Доступны") << "\n";
    
    // Статус процессов
    bool processesRunning = ProcessBlocker::isYandexProcessRunning();
    std::cout << "Процессы Яндекс: " << (processesRunning ? "⚠️ Запущены" : "✅ Не найдены") << "\n";
    
    // Статус Firefox
    bool firefoxBlocked = FirefoxBlocker::isYandexBlockedInFirefox();
    std::cout << "Firefox: " << (firefoxBlocked ? "🚫 Настроен" : "⚠️ Не настроен") << "\n";
}

void removeAllBlocks() {
    std::cout << "Удаляем все блокировки...\n";
    
    // Разблокируем сайты
    std::vector<std::string> sites = {"yandex.ru", "ya.ru", "yandex.com"};
    for (const auto& site : sites) {
        Blocker::unblockSite(site);
    }
    
    // Восстанавливаем Firefox
    system("rm -f ~/.mozilla/firefox/policies.json");
    
    std::cout << "Все блокировки удалены!\n";
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--daemon") {
        // Режим демона
        std::cout << "Запуск в режиме демона... (Ctrl+C для остановки)\n";
        while (true) {
            ProcessBlocker::killYandexProcesses();
            std::this_thread::sleep_for(std::chrono::seconds(30)); // Проверяем каждые 30 секунд
        }
        return 0;
    }
    
    std::cout << "🔥 YANDEX COMPLETE BLOCKER v1.0.0 🔥\n";
    std::cout << "Для линукс GitHub: Walen0k-GiT\n\n";
    
    int choice;
    std::string input;
    
    do {
        printMenu();
        std::getline(std::cin, input);
        
        try {
            choice = std::stoi(input);
        } catch (...) {
            choice = -1;
        }
        
        switch (choice) {
            case 1:
                completeBlock();
                break;
            case 2:
                blockSitesOnly();
                break;
            case 3:
                ProcessBlocker::killYandexProcesses();
                break;
            case 4:
                FirefoxBlocker::blockYandexInFirefox();
                break;
            case 5:
                showStatus();
                break;
            case 6:
                removeAllBlocks();
                break;
            case 7:
                ProcessBlocker::createSystemdService();
                break;
            case 0:
                std::cout << "Выход...\n";
                break;
            default:
                std::cout << "Неверный выбор!\n";
        }
        
    } while (choice != 0);
    
    return 0;
}