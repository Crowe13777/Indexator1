#ifndef FILEWALKER_H
#define FILEWALKER_H

#include <QStringList>

class FileWalker {
public:
    explicit FileWalker(const QStringList &extensions);

    QStringList GetFilesInDirectory(const QString &directoryPath) const;

private:
    QStringList m_extensions;
};

#endif // FILEWALKER_H
