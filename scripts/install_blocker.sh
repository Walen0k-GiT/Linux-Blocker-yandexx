#!/bin/bash
echo "Установка Yandex Blocker..."

# Компиляция
make

# Копируем в систему
sudo cp yandex_blocker /usr/local/bin/

# Создаем конфиги
sudo mkdir -p /etc/yandex-blocker
sudo cp data/blocked_sites.txt /etc/yandex-blocker/
sudo cp data/yandex_processes.txt /etc/yandex-blocker/

# Даем права
sudo chmod +x /usr/local/bin/yandex_blocker

echo "Установка завершена! Запускайте: sudo yandex_blocker" 