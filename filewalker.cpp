#include "filewalker.h"
#include <QDir>
#include <QFileInfo>
#include <QDebug>

FileWalker::FileWalker(const QStringList &extensions)
    : m_extensions(extensions) {}

QStringList FileWalker::GetFilesInDirectory(const QString &directoryPath) const {
    QStringList files;
    QDir directory(directoryPath);

    // Проверяем, существует ли каталог
    if (!directory.exists()) {
        qWarning() << "Каталог не существует:" << directoryPath;
        return files;
    }

    directory.setFilter(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);

    // Формируем фильтры по расширениям
    QStringList nameFilters;
    for (const QString &ext : m_extensions) {
        nameFilters << "*." + ext;
    }
    directory.setNameFilters(nameFilters);

    // Получаем список содержимого каталога
    const QStringList entries = directory.entryList();
    for (const QString &entry : entries) {
        QString fullPath = directory.absoluteFilePath(entry);
        QFileInfo fileInfo(fullPath);

        if (fileInfo.isDir()) {
            // Рекурсивный обход подкаталогов
            files << GetFilesInDirectory(fullPath);
        } else if (fileInfo.isFile()) {
            // Проверяем расширение файла (регистронезависимо)
            if (m_extensions.contains(fileInfo.suffix(), Qt::CaseInsensitive)) {
                files << fullPath;
            }
        }
    }

    qDebug() << "Найдено файлов в" << directoryPath << ":" << files.size();
    return files;
}
