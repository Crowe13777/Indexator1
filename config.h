#ifndef CONFIG_H
#define CONFIG_H

#include <QStringList>

class Config {
public:
    Config();

    QStringList GetDirectories() const;
    QStringList GetExtensions() const;

private:
    void LoadSettings();

    QStringList m_directories;
    QStringList m_extensions;
};

#endif // CONFIG_H
