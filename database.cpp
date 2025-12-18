#include "database.h"
#include <sstream>
#include <iomanip>

Database::Database() : conn(nullptr) {}

Database::~Database() {
    disconnect();
}

bool Database::connect() {
    const char* conninfo = "host=localhost port=5432 dbname=scientific_publications user=postgres password=postgres123";
    
    conn = PQconnectdb(conninfo);
    
    if (PQstatus(conn) != CONNECTION_OK) {
        std::cerr << "Ошибка подключения: " << PQerrorMessage(conn) << std::endl;
        PQfinish(conn);
        conn = nullptr;
        return false;
    }
    
    return true;
}

void Database::disconnect() {
    if (conn) {
        PQfinish(conn);
        conn = nullptr;
    }
}

bool Database::createTables() {
    std::vector<std::string> queries = {
        // Таблица авторов
        "CREATE TABLE IF NOT EXISTS authors ("
        "id SERIAL PRIMARY KEY, "
        "name VARCHAR(255) NOT NULL, "
        "affiliation VARCHAR(255), "
        "email VARCHAR(255) UNIQUE"
        ");",
        
        // Таблица журналов
        "CREATE TABLE IF NOT EXISTS journals ("
        "id SERIAL PRIMARY KEY, "
        "name VARCHAR(255) NOT NULL UNIQUE, "
        "publisher VARCHAR(255), "
        "impact_factor DECIMAL(4,2)"
        ");",
        
        // Таблица публикаций
        "CREATE TABLE IF NOT EXISTS publications ("
        "id SERIAL PRIMARY KEY, "
        "title VARCHAR(500) NOT NULL, "
        "author_id INTEGER REFERENCES authors(id), "
        "journal_id INTEGER REFERENCES journals(id), "
        "publication_year INTEGER, "
        "keywords TEXT, "
        "abstract TEXT, "
        "created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP"
        ");",
        
        // Таблица исследовательских проектов
        "CREATE TABLE IF NOT EXISTS research_projects ("
        "id SERIAL PRIMARY KEY, "
        "title VARCHAR(255) NOT NULL, "
        "description TEXT, "
        "author_id INTEGER REFERENCES authors(id), "
        "start_date DATE, "
        "end_date DATE, "
        "budget DECIMAL(12,2)"
        ");",
        
        // Таблица цитирований (связь многие ко многим между публикациями)
        "CREATE TABLE IF NOT EXISTS citations ("
        "id SERIAL PRIMARY KEY, "
        "publication_id INTEGER REFERENCES publications(id), "
        "cited_publication_id INTEGER REFERENCES publications(id), "
        "UNIQUE(publication_id, cited_publication_id)"
        ");"
    };
    
    for (const auto& query : queries) {
        if (!executeQuery(query)) {
            return false;
        }
    }
    
    std::cout << "Таблицы созданы успешно!" << std::endl;
    return true;
}

bool Database::executeQuery(const std::string& query) {
    PGresult* result = PQexec(conn, query.c_str());
    
    if (PQresultStatus(result) != PGRES_COMMAND_OK && PQresultStatus(result) != PGRES_TUPLES_OK) {
        std::cerr << "Ошибка выполнения запроса: " << PQerrorMessage(conn) << std::endl;
        PQclear(result);
        return false;
    }
    
    PQclear(result);
    return true;
}

PGresult* Database::executeSelectQuery(const std::string& query) {
    PGresult* result = PQexec(conn, query.c_str());
    
    if (PQresultStatus(result) != PGRES_TUPLES_OK) {
        std::cerr << "Ошибка выполнения SELECT запроса: " << PQerrorMessage(conn) << std::endl;
        PQclear(result);
        return nullptr;
    }
    
    return result;
}

void Database::printQueryResult(PGresult* result) {
    if (!result) return;
    
    int rows = PQntuples(result);
    int cols = PQnfields(result);
    
    for (int i = 0; i < cols; i++) {
        std::cout << std::setw(15) << PQfname(result, i);
    }
    std::cout << std::endl;
    
    for (int i = 0; i < cols; i++) {
        std::cout << std::setw(15) << "---------------";
    }
    std::cout << std::endl;
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            std::cout << std::setw(15) << PQgetvalue(result, i, j);
        }
        std::cout << std::endl;
    }
    
    std::cout << "\nВсего записей: " << rows << std::endl;
}

bool Database::addAuthor(const std::string& name, const std::string& affiliation, const std::string& email) {
    std::ostringstream query;
    query << "INSERT INTO authors (name, affiliation, email) VALUES ('"
          << name << "', '" << affiliation << "', '" << email << "');";
    
    return executeQuery(query.str());
}

bool Database::addJournal(const std::string& name, const std::string& publisher, double impact_factor) {
    std::ostringstream query;
    query << "INSERT INTO journals (name, publisher, impact_factor) VALUES ('"
          << name << "', '" << publisher << "', " << impact_factor << ");";
    
    return executeQuery(query.str());
}

bool Database::addPublication(const std::string& title, int author_id, int journal_id, int year,
                             const std::string& keywords, const std::string& abstract) {
    std::ostringstream query;
    query << "INSERT INTO publications (title, author_id, journal_id, publication_year, keywords, abstract) VALUES ('"
          << title << "', " << author_id << ", " << journal_id << ", " << year << ", '"
          << keywords << "', '" << abstract << "');";
    
    return executeQuery(query.str());
}

bool Database::addResearchProject(const std::string& title, const std::string& description, int author_id,
                                 const std::string& start_date, const std::string& end_date, double budget) {
    std::ostringstream query;
    query << "INSERT INTO research_projects (title, description, author_id, start_date, end_date, budget) VALUES ('"
          << title << "', '" << description << "', '" << author_id << "', '" << start_date << "', '" << end_date << "', " << budget << ");";
    
    return executeQuery(query.str());
}

bool Database::addCitation(int publication_id, int cited_publication_id) {
    std::ostringstream query;
    query << "INSERT INTO citations (publication_id, cited_publication_id) VALUES ("
          << publication_id << ", " << cited_publication_id << ");";
    
    return executeQuery(query.str());
}

// Запрос 1: Простой SELECT - показать все публикации
void Database::showAllPublications() {
    std::cout << "\n=== Все публикации ===" << std::endl;
    std::string query = "SELECT id, title, publication_year FROM publications ORDER BY publication_year DESC;";
    
    PGresult* result = executeSelectQuery(query);
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}

// Запрос 2: SELECT с WHERE - публикации конкретного автора
void Database::showPublicationsByAuthor(int author_id) {
    std::cout << "\n=== Публикации автора ===" << std::endl;
    std::ostringstream query;
    query << "SELECT p.title, p.publication_year, a.name as author_name "
          << "FROM publications p "
          << "JOIN authors a ON p.author_id = a.id "
          << "WHERE p.author_id = " << author_id << ";";
    
    PGresult* result = executeSelectQuery(query.str());
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}

// Запрос 3: Агрегатные функции - статистика по журналам
void Database::showJournalStatistics() {
    std::cout << "\n=== Статистика по журналам ===" << std::endl;
    std::string query = 
        "SELECT j.name, j.impact_factor, COUNT(p.id) as publication_count, "
        "AVG(p.publication_year) as avg_year "
        "FROM journals j "
        "LEFT JOIN publications p ON j.id = p.journal_id "
        "GROUP BY j.id, j.name, j.impact_factor "
        "ORDER BY publication_count DESC;";
    
    PGresult* result = executeSelectQuery(query);
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}

// Запрос 4: LIKE поиск по ключевым словам
void Database::searchPublicationsByKeyword(const std::string& keyword) {
    std::cout << "\n=== Поиск по ключевым словам ===" << std::endl;
    std::ostringstream query;
    query << "SELECT title, keywords, publication_year "
          << "FROM publications "
          << "WHERE keywords ILIKE '%" << keyword << "%' "
          << "OR title ILIKE '%" << keyword << "%';";
    
    PGresult* result = executeSelectQuery(query.str());
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}

// Запрос 5: GROUP BY с COUNT - авторы с количеством публикаций
void Database::showAuthorsWithPublicationCount() {
    std::cout << "\n=== Авторы и количество публикаций ===" << std::endl;
    std::string query = 
        "SELECT a.name, a.affiliation, COUNT(p.id) as publication_count "
        "FROM authors a "
        "LEFT JOIN publications p ON a.id = p.author_id "
        "GROUP BY a.id, a.name, a.affiliation "
        "HAVING COUNT(p.id) > 0 "
        "ORDER BY publication_count DESC;";
    
    PGresult* result = executeSelectQuery(query);
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}

// Запрос 6: BETWEEN - публикации за период
void Database::showPublicationsByPeriod(int start_year, int end_year) {
    std::cout << "\n=== Публикации за период ===" << std::endl;
    std::ostringstream query;
    query << "SELECT p.title, a.name as author, j.name as journal, p.publication_year "
          << "FROM publications p "
          << "JOIN authors a ON p.author_id = a.id "
          << "JOIN journals j ON p.journal_id = j.id "
          << "WHERE p.publication_year BETWEEN " << start_year << " AND " << end_year << " "
          << "ORDER BY p.publication_year;";
    
    PGresult* result = executeSelectQuery(query.str());
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}

// Запрос 7: INNER JOIN - полная информация о публикациях
void Database::showFullPublicationInfo() {
    std::cout << "\n=== Полная информация о публикациях ===" << std::endl;
    std::string query = 
        "SELECT p.title, a.name as author, a.affiliation, j.name as journal, "
        "j.impact_factor, p.publication_year "
        "FROM publications p "
        "INNER JOIN authors a ON p.author_id = a.id "
        "INNER JOIN journals j ON p.journal_id = j.id "
        "ORDER BY p.publication_year DESC;";
    
    PGresult* result = executeSelectQuery(query);
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}

// Запрос 8: LEFT JOIN - журналы без публикаций
void Database::showJournalsWithoutPublications() {
    std::cout << "\n=== Журналы без публикаций ===" << std::endl;
    std::string query = 
        "SELECT j.name, j.publisher, j.impact_factor "
        "FROM journals j "
        "LEFT JOIN publications p ON j.id = p.journal_id "
        "WHERE p.id IS NULL;";
    
    PGresult* result = executeSelectQuery(query);
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}

// Запрос 9: Подзапрос - самые цитируемые публикации
void Database::showTopCitedPublications() {
    std::cout << "\n=== Самые цитируемые публикации ===" << std::endl;
    std::string query = 
        "SELECT p.title, a.name as author, "
        "(SELECT COUNT(*) FROM citations c WHERE c.cited_publication_id = p.id) as citation_count "
        "FROM publications p "
        "JOIN authors a ON p.author_id = a.id "
        "WHERE (SELECT COUNT(*) FROM citations c WHERE c.cited_publication_id = p.id) > 0 "
        "ORDER BY citation_count DESC;";
    
    PGresult* result = executeSelectQuery(query);
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}

// Запрос 10: JOIN с условием - публикации в журналах с высоким импакт-фактором
void Database::showPublicationsByImpactFactor(double min_impact) {
    std::cout << "\n=== Публикации в высокорейтинговых журналах ===" << std::endl;
    std::ostringstream query;
    query << "SELECT p.title, a.name as author, j.name as journal, j.impact_factor "
          << "FROM publications p "
          << "JOIN authors a ON p.author_id = a.id "
          << "JOIN journals j ON p.journal_id = j.id "
          << "WHERE j.impact_factor >= " << min_impact << " "
          << "ORDER BY j.impact_factor DESC;";
    
    PGresult* result = executeSelectQuery(query.str());
    if (result) {
        printQueryResult(result);
        PQclear(result);
    }
}