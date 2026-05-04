#include <QCoreApplication>
#include <QDebug>
#include "config.h"
#include "filewalker.h"
#include "textprocessor.h"
#include "databasehandler.h"
#include "indexator.h"

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    qDebug() << "Запуск индексатора";
    qDebug() << "Версия Qt:" << qVersion();

    try {
        // Создаём компоненты
        Config config;
        FileWalker fileWalker(config.GetExtensions());
        TextProcessor textProcessor(3, 32); // Минимальная длина слова 3, максимальная 32
        DatabaseHandler databaseHandler;

        // Создаём и запускаем индексатор
        Indexator indexator(config, fileWalker, textProcessor, databaseHandler);
        indexator.StartIndexing();

    } catch (const std::exception &e) {
        qCritical() << "Критическая ошибка:" << e.what();
        return 1;
    }

    qDebug() << "Программа завершена успешно";
    return 0;
}
