#include <iostream>
#include "database.h"

int main() {
    Database db;
    
    std::cout << "=== ДЕМОНСТРАЦИЯ СИСТЕМЫ УЧЕТА НАУЧНЫХ ПУБЛИКАЦИЙ ===" << std::endl;
    
    if (!db.connect()) {
        std::cerr << "Ошибка подключения к базе данных!" << std::endl;
        return 1;
    }
    
    std::cout << "✓ Подключение к PostgreSQL успешно!" << std::endl;
    
    std::cout << "\n1. ПРОСТОЙ SELECT - Все публикации:" << std::endl;
    db.showAllPublications();
    
    std::cout << "\n2. SELECT с WHERE - Публикации автора ID=1:" << std::endl;
    db.showPublicationsByAuthor(1);
    
    std::cout << "\n3. АГРЕГАТНЫЕ ФУНКЦИИ - Статистика по журналам:" << std::endl;
    db.showJournalStatistics();
    
    std::cout << "\n4. LIKE ПОИСК - Поиск по слову 'машинное':" << std::endl;
    db.searchPublicationsByKeyword("машинное");
    
    std::cout << "\n5. GROUP BY + HAVING - Авторы с публикациями:" << std::endl;
    db.showAuthorsWithPublicationCount();
    
    std::cout << "\n6. BETWEEN - Публикации 2022-2023:" << std::endl;
    db.showPublicationsByPeriod(2022, 2023);
    
    std::cout << "\n7. INNER JOIN - Полная информация о публикациях:" << std::endl;
    db.showFullPublicationInfo();
    
    std::cout << "\n8. LEFT JOIN - Журналы без публикаций:" << std::endl;
    db.showJournalsWithoutPublications();
    
    std::cout << "\n9. ПОДЗАПРОС - Самые цитируемые публикации:" << std::endl;
    db.showTopCitedPublications();
    
    std::cout << "\n10. JOIN с условием - Публикации в журналах с импакт-фактором >= 2.0:" << std::endl;
    db.showPublicationsByImpactFactor(2.0);
    
    return 0;
}