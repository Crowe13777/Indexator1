#include "config.h"
#include <QSettings>
#include <QDebug>

Config::Config() {
    LoadSettings();
}

void Config::LoadSettings() {
    // Локальный объект — не нужно выделять память через new
    QSettings settings("config.ini", QSettings::IniFormat);

    // Загрузка каталогов для индексации
    QString dirs = settings.value("Paths/directories").toString().trimmed();
    if (dirs.isEmpty()) {
        qWarning() << "Предупреждение: не указаны каталоги для индексации в config.ini";
        m_directories.clear();
    } else {
        m_directories = dirs.split(",", Qt::SkipEmptyParts);
        // Удаляем лишние пробелы в каждом пути
        for (auto &dir : m_directories) {
            dir = dir.trimmed();
        }
    }

    // Загрузка расширений файлов
    QString exts = settings.value("Settings/extensions").toString().trimmed().toLower();
    if (exts.isEmpty()) {
        qWarning() << "Предупреждение: не указаны расширения файлов в config.ini";
        m_extensions.clear();
    } else {
        m_extensions = exts.split(",", Qt::SkipEmptyParts);
        // Удаляем лишние пробелы в каждом расширении
        for (auto &ext : m_extensions) {
            ext = ext.trimmed();
        }
    }

    qDebug() << "Загружены настройки:";
    qDebug() << "  Каталоги:" << m_directories;
    qDebug() << "  Расширения:" << m_extensions;
}

QStringList Config::GetDirectories() const {
    return m_directories;
}

QStringList Config::GetExtensions() const {
    return m_extensions;
}
