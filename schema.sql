-- Схема базы данных для системы учета научных публикаций
-- Создание базы данных
CREATE DATABASE scientific_publications;

-- Подключение к базе данных
\c scientific_publications;

-- Таблица авторов
CREATE TABLE authors (
    id SERIAL PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    affiliation VARCHAR(255),
    email VARCHAR(255) UNIQUE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Таблица журналов
CREATE TABLE journals (
    id SERIAL PRIMARY KEY,
    name VARCHAR(255) NOT NULL UNIQUE,
    publisher VARCHAR(255),
    impact_factor DECIMAL(4,2),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Таблица публикаций
CREATE TABLE publications (
    id SERIAL PRIMARY KEY,
    title VARCHAR(500) NOT NULL,
    author_id INTEGER REFERENCES authors(id) ON DELETE CASCADE,
    journal_id INTEGER REFERENCES journals(id) ON DELETE CASCADE,
    publication_year INTEGER CHECK (publication_year > 1900 AND publication_year <= EXTRACT(YEAR FROM CURRENT_DATE)),
    keywords TEXT,
    abstract TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Таблица исследовательских проектов
CREATE TABLE research_projects (
    id SERIAL PRIMARY KEY,
    title VARCHAR(255) NOT NULL,
    description TEXT,
    author_id INTEGER REFERENCES authors(id) ON DELETE CASCADE,
    start_date DATE,
    end_date DATE,
    budget DECIMAL(12,2) CHECK (budget >= 0),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Таблица цитирований (связь многие ко многим между публикациями)
CREATE TABLE citations (
    id SERIAL PRIMARY KEY,
    publication_id INTEGER REFERENCES publications(id) ON DELETE CASCADE,
    cited_publication_id INTEGER REFERENCES publications(id) ON DELETE CASCADE,
    citation_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    UNIQUE(publication_id, cited_publication_id),
    CHECK (publication_id != cited_publication_id)
);

-- Индексы для улучшения производительности
CREATE INDEX idx_publications_author ON publications(author_id);
CREATE INDEX idx_publications_journal ON publications(journal_id);
CREATE INDEX idx_publications_year ON publications(publication_year);
CREATE INDEX idx_citations_publication ON citations(publication_id);
CREATE INDEX idx_citations_cited ON citations(cited_publication_id);

-- Тестовые данные
INSERT INTO authors (name, affiliation, email) VALUES
('Иван Петров', 'МГУ', 'petrov@msu.ru'),
('Анна Сидорова', 'СПбГУ', 'sidorova@spbu.ru'),
('Михаил Козлов', 'МФТИ', 'kozlov@mipt.ru');

INSERT INTO journals (name, publisher, impact_factor) VALUES
('Журнал вычислительной математики', 'Наука', 2.5),
('Прикладная информатика', 'Техносфера', 1.8),
('Математическое моделирование', 'РАН', 3.2);

INSERT INTO publications (title, author_id, journal_id, publication_year, keywords, abstract) VALUES
('Алгоритмы машинного обучения', 1, 1, 2023, 'машинное обучение, алгоритмы', 'Исследование современных алгоритмов машинного обучения'),
('Базы данных в облачных системах', 2, 2, 2022, 'базы данных, облачные технологии', 'Анализ производительности баз данных в облаке'),
('Квантовые вычисления', 3, 3, 2023, 'квантовые вычисления, физика', 'Применение квантовых алгоритмов в криптографии');

INSERT INTO research_projects (title, description, author_id, start_date, end_date, budget) VALUES
('Разработка ИИ системы', 'Создание системы искусственного интеллекта для анализа данных', 1,'2023-01-01', '2024-12-31', 5000000.00),
('Квантовая криптография', 'Исследование методов квантовой криптографии', 2, '2022-06-01', '2025-05-31', 3000000.00);

INSERT INTO citations (publication_id, cited_publication_id) VALUES
(1, 2),
(3, 1);
