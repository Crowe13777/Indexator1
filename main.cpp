#include <QCoreApplication>
#include <QSettings>
#include <QDir>
#include <QFile>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>    // Добавьте эту строку
#include <QSqlDriver> // Добавьте эту строку
#include <QStringList>
#include <QRegularExpression>
#include <QDebug>
class Indexator {
private:
    QSettings *settings;
    QStringList directories;
    QStringList extensions;

    void createDatabaseStructure() {
        QSqlQuery query;

        // Таблица документов
        query.exec("CREATE TABLE IF NOT EXISTS Documents ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "path TEXT UNIQUE NOT NULL)");

        // Таблица слов
        query.exec("CREATE TABLE IF NOT EXISTS Words ("
                   "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                   "word TEXT UNIQUE NOT NULL)");

        // Промежуточная таблица с частотами
        query.exec("CREATE TABLE IF NOT EXISTS DocumentWords ("
                   "document_id INTEGER, "
                   "word_id INTEGER, "
                   "frequency INTEGER DEFAULT 1, "
                   "PRIMARY KEY (document_id, word_id), "
                   "FOREIGN KEY (document_id) REFERENCES Documents(id) ON DELETE CASCADE, "
                   "FOREIGN KEY (word_id) REFERENCES Words(id) ON DELETE CASCADE)");
    }

    bool setupDatabase() {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("indexator.db");

        if (!db.open()) {
            qDebug() << "Ошибка открытия базы данных:" << db.lastError().text();
            return false;
        }

        createDatabaseStructure();
        return true;
    }

    QStringList getFilesInDirectory(const QString &directoryPath) {
        QStringList files;
        QDir directory(directoryPath);
        directory.setFilter(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);

        // Формируем фильтры по расширениям
        QStringList nameFilters;
        foreach (const QString &ext, extensions) {
            nameFilters << "*." + ext;
        }
        directory.setNameFilters(nameFilters);

        foreach (const QString &entry, directory.entryList()) {
            QString fullPath = directoryPath + "/" + entry;
            QFileInfo fileInfo(fullPath);

            if (fileInfo.isDir()) {
                // Рекурсивный обход подкаталогов
                files << getFilesInDirectory(fullPath);
            } else {
                if (extensions.contains(fileInfo.suffix(), Qt::CaseInsensitive)) {
                    files << fullPath;
                }
            }
        }
        return files;
    }

    QMap<QString, int> processTextFile(const QString &filePath) {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Не удалось открыть файл:" << filePath;
            return QMap<QString, int>();
        }

        QTextStream in(&file);
        QString text = in.readAll();
        file.close();

        // Очистка текста
        text = text.toLower();
        text.replace(QRegularExpression("[^\\w\\s]"), " "); // Удаляем знаки препинания
        text.replace(QRegularExpression("\\s+"), " ");    // Заменяем множественные пробелы на один

        QStringList words = text.split(" ", Qt::SkipEmptyParts);
        QMap<QString, int> wordFrequency;

        foreach (const QString &word, words) {
            // Фильтруем слова по длине (3–32 символа)
            if (word.length() >= 3 && word.length() <= 32) {
                wordFrequency[word]++;
            }
        }

        return wordFrequency;
    }

    void saveToDatabase(const QString &filePath, const QMap<QString, int> &wordFrequency) {
        QSqlQuery query;

        // Добавляем документ в таблицу Documents
        query.prepare("INSERT OR IGNORE INTO Documents (path) VALUES (:path)");
        query.bindValue(":path", filePath);
        query.exec();

        // Получаем ID документа
        query.exec("SELECT id FROM Documents WHERE path = '" + filePath + "'");
        int documentId = -1;
        if (query.next()) {
            documentId = query.value(0).toInt();
        }

        if (documentId == -1) return;

        foreach (const QString &word, wordFrequency.keys()) {
            // Добавляем слово в таблицу Words
            query.prepare("INSERT OR IGNORE INTO Words (word) VALUES (:word)");
            query.bindValue(":word", word);
            query.exec();

            // Получаем ID слова
            query.exec("SELECT id FROM Words WHERE word = '" + word + "'");
            int wordId = -1;
            if (query.next()) {
                wordId = query.value(0).toInt();
            }

            if (wordId == -1) continue;

            // Обновляем или добавляем запись в DocumentWords
            query.prepare("INSERT INTO DocumentWords (document_id, word_id, frequency) "
                         "VALUES (:document_id, :word_id, :frequency) "
                         "ON CONFLICT(document_id, word_id) "
                         "DO UPDATE SET frequency = frequency + excluded.frequency");
            query.bindValue(":document_id", documentId);
            query.bindValue(":word_id", wordId);
            query.bindValue(":frequency", wordFrequency[word]);
            query.exec();
        }
    }

public:
    Indexator() {
        settings = new QSettings("config.ini", QSettings::IniFormat);
        loadSettings();
    }

    ~Indexator() {
        delete settings;
    }

    void loadSettings() {
        // Загрузка каталогов для индексации
        directories = settings->value("Paths/directories").toString().split(",", Qt::SkipEmptyParts);

        // Загрузка расширений файлов
        extensions = settings->value("Settings/extensions").toString().split(",", Qt::SkipEmptyParts);
    }

    void startIndexing() {
        if (!setupDatabase()) {
            return;
        }

        foreach (const QString &directory, directories) {
            qDebug() << "Индексация каталога:" << directory;
            QStringList files = getFilesInDirectory(directory);

            foreach (const QString &file, files) {
                qDebug() << "Обработка файла:" << file;
                QMap<QString, int> wordFrequency = processTextFile(file);
                saveToDatabase(file, wordFrequency);
            }
        }
        qDebug() << "Индексация завершена!";
     }
 };

 int main(int argc, char *argv[])
 {
     QCoreApplication app(argc, argv);

     Indexator indexator;
     indexator.startIndexing();

     return app.exec();
 }
