#include <iostream>
#include <string>
#include <vector>
#include "database.h"

void showMenu() {
    std::cout << "\n=== Система учета научных публикаций ===" << std::endl;
    std::cout << "=== ДОБАВЛЕНИЕ ДАННЫХ ===" << std::endl;
    std::cout << "1. Добавить автора" << std::endl;
    std::cout << "2. Добавить журнал" << std::endl;
    std::cout << "3. Добавить публикацию" << std::endl;
    std::cout << "4. Добавить исследовательский проект" << std::endl;
    std::cout << "5. Добавить цитирование" << std::endl;
    std::cout << "\n=== 10 РАЗЛИЧНЫХ SQL ЗАПРОСОВ ===" << std::endl;
    std::cout << "6. [SELECT] Показать все публикации" << std::endl;
    std::cout << "7. [WHERE] Показать публикации автора" << std::endl;
    std::cout << "8. [COUNT/AVG] Статистика по журналам" << std::endl;
    std::cout << "9. [LIKE] Поиск по ключевым словам" << std::endl;
    std::cout << "10. [GROUP BY] Авторы с количеством публикаций" << std::endl;
    std::cout << "11. [BETWEEN] Публикации за период" << std::endl;
    std::cout << "12. [INNER JOIN] Полная информация о публикациях" << std::endl;
    std::cout << "13. [LEFT JOIN] Журналы без публикаций" << std::endl;
    std::cout << "14. [ПОДЗАПРОС] Самые цитируемые публикации" << std::endl;
    std::cout << "15. [JOIN+WHERE] Публикации в высокорейтинговых журналах" << std::endl;
    std::cout << "\n0. Выход" << std::endl;
    std::cout << "Выберите опцию: ";
}

int main() {
    Database db;
    
    if (!db.connect()) {
        std::cerr << "Ошибка подключения к базе данных!" << std::endl;
        return 1;
    }
    
    std::cout << "Подключение к базе данных успешно!" << std::endl;
    
    // Создаем таблицы
    if (!db.createTables()) {
        std::cerr << "Ошибка создания таблиц!" << std::endl;
        return 1;
    }
    
    int choice;
    std::string input;
    
    while (true) {
        showMenu();
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: {
                std::string name, affiliation, email;
                std::cout << "Введите имя автора: ";
                std::getline(std::cin, name);
                std::cout << "Введите организацию: ";
                std::getline(std::cin, affiliation);
                std::cout << "Введите email: ";
                std::getline(std::cin, email);
                
                if (db.addAuthor(name, affiliation, email)) {
                    std::cout << "Автор добавлен успешно!" << std::endl;
                } else {
                    std::cout << "Ошибка добавления автора!" << std::endl;
                }
                break;
            }
            case 2: {
                std::string name, publisher;
                double impact_factor;
                std::cout << "Введите название журнала: ";
                std::getline(std::cin, name);
                std::cout << "Введите издательство: ";
                std::getline(std::cin, publisher);
                std::cout << "Введите импакт-фактор: ";
                std::cin >> impact_factor;
                
                if (db.addJournal(name, publisher, impact_factor)) {
                    std::cout << "Журнал добавлен успешно!" << std::endl;
                } else {
                    std::cout << "Ошибка добавления журнала!" << std::endl;
                }
                break;
            }
            case 3: {
                std::string title, keywords, abstract;
                int author_id, journal_id, year;
                std::cout << "Введите название публикации: ";
                std::getline(std::cin, title);
                std::cout << "Введите ID автора: ";
                std::cin >> author_id;
                std::cout << "Введите ID журнала: ";
                std::cin >> journal_id;
                std::cout << "Введите год публикации: ";
                std::cin >> year;
                std::cin.ignore();
                std::cout << "Введите ключевые слова: ";
                std::getline(std::cin, keywords);
                std::cout << "Введите аннотацию: ";
                std::getline(std::cin, abstract);
                
                if (db.addPublication(title, author_id, journal_id, year, keywords, abstract)) {
                    std::cout << "Публикация добавлена успешно!" << std::endl;
                } else {
                    std::cout << "Ошибка добавления публикации!" << std::endl;
                }
                break;
            }
            case 4: {
                std::string title, description, start_date, end_date;
                double budget;
                std::cout << "Введите название проекта: ";
                std::getline(std::cin, title);
                std::cout << "Введите описание: ";
                std::getline(std::cin, description);
                std::cout << "Введите дату начала (YYYY-MM-DD): ";
                std::getline(std::cin, start_date);
                std::cout << "Введите дату окончания (YYYY-MM-DD): ";
                std::getline(std::cin, end_date);
                std::cout << "Введите бюджет: ";
                std::cin >> budget;
                
                if (db.addResearchProject(title, description, start_date, end_date, budget)) {
                    std::cout << "Проект добавлен успешно!" << std::endl;
                } else {
                    std::cout << "Ошибка добавления проекта!" << std::endl;
                }
                break;
            }
            case 5: {
                int publication_id, cited_publication_id;
                std::cout << "Введите ID публикации: ";
                std::cin >> publication_id;
                std::cout << "Введите ID цитируемой публикации: ";
                std::cin >> cited_publication_id;
                
                if (db.addCitation(publication_id, cited_publication_id)) {
                    std::cout << "Цитирование добавлено успешно!" << std::endl;
                } else {
                    std::cout << "Ошибка добавления цитирования!" << std::endl;
                }
                break;
            }
            
            case 6: // Запрос 1: Простой SELECT
                std::cout << "\n[ЗАПРОС 1: SELECT] Все публикации" << std::endl;
                db.showAllPublications();
                break;
                
            case 7: { // Запрос 2: SELECT с WHERE
                int author_id;
                std::cout << "\n[ЗАПРОС 2: WHERE] Публикации автора" << std::endl;
                std::cout << "Введите ID автора: ";
                std::cin >> author_id;
                db.showPublicationsByAuthor(author_id);
                break;
            }
            
            case 8: // Запрос 3: Агрегатные функции
                std::cout << "\n[ЗАПРОС 3: COUNT/AVG] Статистика по журналам" << std::endl;
                db.showJournalStatistics();
                break;
                
            case 9: { // Запрос 4: LIKE поиск
                std::string keyword;
                std::cout << "\n[ЗАПРОС 4: LIKE] Поиск по ключевым словам" << std::endl;
                std::cout << "Введите ключевое слово: ";
                std::getline(std::cin, keyword);
                db.searchPublicationsByKeyword(keyword);
                break;
            }
            
            case 10: // Запрос 5: GROUP BY
                std::cout << "\n[ЗАПРОС 5: GROUP BY] Авторы с количеством публикаций" << std::endl;
                db.showAuthorsWithPublicationCount();
                break;
                
            case 11: { // Запрос 6: BETWEEN
                int start_year, end_year;
                std::cout << "\n[ЗАПРОС 6: BETWEEN] Публикации за период" << std::endl;
                std::cout << "Введите начальный год: ";
                std::cin >> start_year;
                std::cout << "Введите конечный год: ";
                std::cin >> end_year;
                db.showPublicationsByPeriod(start_year, end_year);
                break;
            }
            
            case 12: // Запрос 7: INNER JOIN
                std::cout << "\n[ЗАПРОС 7: INNER JOIN] Полная информация о публикациях" << std::endl;
                db.showFullPublicationInfo();
                break;
                
            case 13: // Запрос 8: LEFT JOIN
                std::cout << "\n[ЗАПРОС 8: LEFT JOIN] Журналы без публикаций" << std::endl;
                db.showJournalsWithoutPublications();
                break;
                
            case 14: // Запрос 9: Подзапрос
                std::cout << "\n[ЗАПРОС 9: ПОДЗАПРОС] Самые цитируемые публикации" << std::endl;
                db.showTopCitedPublications();
                break;
                
            case 15: { // Запрос 10: JOIN с условием
                double min_impact;
                std::cout << "\n[ЗАПРОС 10: JOIN+WHERE] Публикации в высокорейтинговых журналах" << std::endl;
                std::cout << "Введите минимальный импакт-фактор: ";
                std::cin >> min_impact;
                db.showPublicationsByImpactFactor(min_impact);
                break;
            }
            
            case 0:
                std::cout << "До свидания!" << std::endl;
                return 0;
            default:
                std::cout << "Неверный выбор!" << std::endl;
        }
    }
    
    return 0;
}