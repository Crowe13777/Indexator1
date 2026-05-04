#include "databasehandler.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QSqlDriver>

DatabaseHandler::DatabaseHandler() {}

DatabaseHandler::~DatabaseHandler() {
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DatabaseHandler::SetupDatabase(const QString &dbName) {
    m_dbName = dbName;

    // Создаём подключение с уникальным именем
    m_db = QSqlDatabase::addDatabase("QSQLITE", "main_connection");
    m_db.setDatabaseName(m_dbName);

    if (!m_db.open()) {
        qDebug() << "Ошибка открытия базы данных:" << m_db.lastError().text();
        return false;
    }

    // Включаем поддержку внешних ключей
    QSqlQuery query(m_db);
    query.exec("PRAGMA foreign_keys = ON");

    CreateDatabaseStructure();
    qDebug() << "База данных успешно создана/открыта:" << m_dbName;
    return true;
}

void DatabaseHandler::CreateDatabaseStructure() {
    QSqlQuery query(m_db);

    // Начинаем транзакцию для ускорения создания таблиц
    m_db.transaction();

    // Таблица документов
    bool success = query.exec(
        "CREATE TABLE IF NOT EXISTS Documents ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "path TEXT UNIQUE NOT NULL)"
    );
    if (!success) {
        qWarning() << "Ошибка создания таблицы Documents:" << query.lastError().text();
    }

    // Таблица слов
    success = query.exec(
        "CREATE TABLE IF NOT EXISTS Words ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "word TEXT UNIQUE NOT NULL)"
    );
    if (!success) {
        qWarning() << "Ошибка создания таблицы Words:" << query.lastError().text();
    }

    // Промежуточная таблица с частотами
    success = query.exec(
        "CREATE TABLE IF NOT EXISTS DocumentWords ("
        "document_id INTEGER, "
        "word_id INTEGER, "
        "frequency INTEGER DEFAULT 1, "
        "PRIMARY KEY (document_id, word_id), "
        "FOREIGN KEY (document_id) REFERENCES Documents(id) ON DELETE CASCADE, "
        "FOREIGN KEY (word_id) REFERENCES Words(id) ON DELETE CASCADE)"
    );
    if (!success) {
        qWarning() << "Ошибка создания таблицы DocumentWords:" << query.lastError().text();
    }

    // Создаём индексы для ускорения поиска
    query.exec("CREATE INDEX IF NOT EXISTS idx_documents_path ON Documents(path)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_words_word ON Words(word)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_documentwords_doc ON DocumentWords(document_id)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_documentwords_word ON DocumentWords(word_id)");

    m_db.commit();

    qDebug() << "Структура базы данных создана";
}

void DatabaseHandler::SaveToDatabase(const QString &filePath,
                                      const QMap<QString, int> &wordFrequency) {
    QSqlQuery query(m_db);

    // Начинаем транзакцию для ускорения вставки
    m_db.transaction();

    try {
        // Добавляем документ в таблицу Documents
        query.prepare("INSERT OR IGNORE INTO Documents (path) VALUES (:path)");
        query.bindValue(":path", filePath);
        if (!query.exec()) {
            qWarning() << "Ошибка вставки документа:" << query.lastError().text();
            m_db.rollback();
            return;
        }

        // Получаем ID документа
        query.prepare("SELECT id FROM Documents WHERE path = :path");
        query.bindValue(":path", filePath);
        query.exec();

        int documentId = -1;
        if (query.next()) {
            documentId = query.value(0).toInt();
        }

        if (documentId == -1) {
            qWarning() << "Не удалось получить ID документа";
            m_db.rollback();
            return;
        }

        // Добавляем все слова
        for (auto it = wordFrequency.constBegin(); it != wordFrequency.constEnd(); ++it) {
            const QString &word = it.key();
            int frequency = it.value();

            // Добавляем слово в таблицу Words
            query.prepare("INSERT OR IGNORE INTO Words (word) VALUES (:word)");
            query.bindValue(":word", word);
            if (!query.exec()) {
                qWarning() << "Ошибка вставки слова:" << query.lastError().text();
                continue;
            }

            // Получаем ID слова
            query.prepare("SELECT id FROM Words WHERE word = :word");
            query.bindValue(":word", word);
            query.exec();

            int wordId = -1;
            if (query.next()) {
                wordId = query.value(0).toInt();
            }

            if (wordId == -1) {
                qWarning() << "Не удалось получить ID слова:" << word;
                continue;
            }

            // Обновляем или добавляем запись в DocumentWords
            query.prepare(
                "INSERT INTO DocumentWords (document_id, word_id, frequency) "
                "VALUES (:documentId, :wordId, :frequency) "
                "ON CONFLICT(document_id, word_id) "
                "DO UPDATE SET frequency = frequency + :frequency2"
            );
            query.bindValue(":documentId", documentId);
            query.bindValue(":wordId", wordId);
            query.bindValue(":frequency", frequency);
            query.bindValue(":frequency2", frequency);
            if (!query.exec()) {
                qWarning() << "Ошибка вставки/обновления DocumentWords:" << query.lastError().text();
            }
        }

        m_db.commit();
        qDebug() << "Файл индексирован в БД:" << filePath;

    } catch (const std::exception &e) {
        qWarning() << "Исключение при сохранении в БД:" << e.what();
        m_db.rollback();
    }
}
