#include "indexator.h"
#include <QDebug>
#include <QElapsedTimer>

Indexator::Indexator(const Config &config,
                     const FileWalker &fileWalker,
                     const TextProcessor &textProcessor,
                     DatabaseHandler &databaseHandler)
    : m_config(config)
    , m_fileWalker(fileWalker)
    , m_textProcessor(textProcessor)
    , m_databaseHandler(databaseHandler) {}

void Indexator::StartIndexing() {
    QElapsedTimer timer;
    timer.start();

    qDebug() << "=== Начало индексации ===";

    if (!m_databaseHandler.SetupDatabase()) {
        qCritical() << "Не удалось настроить базу данных. Индексация прервана.";
        return;
    }

    QStringList directories = m_config.GetDirectories();
    if (directories.isEmpty()) {
        qWarning() << "Нет каталогов для индексации.";
        return;
    }

    QStringList extensions = m_config.GetExtensions();
    if (extensions.isEmpty()) {
        qWarning() << "Нет расширений файлов для индексации.";
        return;
    }

    int totalFiles = 0;
    int totalDirs = 0;

    for (const QString &directory : directories) {
        qDebug() << "\n--- Индексация каталога:" << directory << "---";
        QStringList files = m_fileWalker.GetFilesInDirectory(directory);
        totalDirs++;

        int dirFileCount = 0;
        for (const QString &file : files) {
            qDebug() << "  Обработка файла:" << file;
            QMap<QString, int> wordFrequency = m_textProcessor.ProcessTextFile(file);

            if (!wordFrequency.isEmpty()) {
                m_databaseHandler.SaveToDatabase(file, wordFrequency);
                dirFileCount++;
            } else {
                qDebug() << "  Файл пуст или не содержит слов:";
            }
        }

        totalFiles += dirFileCount;
        qDebug() << "  Обработано файлов в каталоге:" << dirFileCount;
    }

    qint64 elapsedMs = timer.elapsed();

    qDebug() << "\n=== Индексация завершена! ===";
    qDebug() << "Просмотрено каталогов:" << totalDirs;
    qDebug() << "Индексировано файлов:" << totalFiles;
    qDebug() << "Затраченное время:" << elapsedMs << "мс";

    if (elapsedMs > 0) {
        double filesPerSecond = (static_cast<double>(totalFiles) / elapsedMs) * 1000.0;
        qDebug() << "Скорость индексации:" << qRound(filesPerSecond) << "файлов/сек";
    }
}
