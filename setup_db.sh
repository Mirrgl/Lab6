#!/bin/bash

echo "Настройка базы данных PostgreSQL..."

# Создаем базу данных
sudo -u postgres createdb scientific_publications 2>/dev/null || echo "База данных уже существует"

# Устанавливаем пароль для пользователя postgres
sudo -u postgres psql -c "ALTER USER postgres PASSWORD 'postgres123';"

# Создаем схему и тестовые данные
sudo -u postgres psql -d scientific_publications -f schema.sql

echo "База данных настроена!"
echo "Параметры подключения:"
echo "  База данных: scientific_publications"
echo "  Пользователь: postgres"
echo "  Пароль: postgres123"
echo "  Хост: localhost"
echo "  Порт: 5432"