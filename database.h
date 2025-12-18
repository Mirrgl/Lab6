#ifndef DATABASE_H
#define DATABASE_H

#include <libpq-fe.h>
#include <string>
#include <iostream>
#include <vector>

class Database {
private:
    PGconn* conn;
    
public:
    Database();
    ~Database();
    
    bool connect();
    void disconnect();
    bool createTables();
    
    bool addAuthor(const std::string& name, const std::string& affiliation, const std::string& email);
    bool addJournal(const std::string& name, const std::string& publisher, double impact_factor);
    bool addPublication(const std::string& title, int author_id, int journal_id, int year, 
                       const std::string& keywords, const std::string& abstract);
    bool addResearchProject(const std::string& title, const std::string& description, 
                           const std::string& start_date, const std::string& end_date, double budget);
    bool addCitation(int publication_id, int cited_publication_id);
    
    // Методы для запросов (10 различных запросов)
    void showAllPublications();                    // 1. Простой SELECT
    void showPublicationsByAuthor(int author_id);  // 2. SELECT с WHERE
    void showJournalStatistics();                  // 3. Агрегатные функции (COUNT, AVG)
    void searchPublicationsByKeyword(const std::string& keyword); // 4. LIKE поиск
    void showAuthorsWithPublicationCount();        // 5. GROUP BY с COUNT
    void showPublicationsByPeriod(int start_year, int end_year); // 6. BETWEEN
    void showFullPublicationInfo();                // 7. INNER JOIN
    void showJournalsWithoutPublications();        // 8. LEFT JOIN
    void showTopCitedPublications();               // 9. Подзапрос
    void showPublicationsByImpactFactor(double min_impact); // 10. JOIN с условием
    
private:
    bool executeQuery(const std::string& query);
    PGresult* executeSelectQuery(const std::string& query);
    void printQueryResult(PGresult* result);
};

#endif