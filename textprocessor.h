#ifndef TEXTPROCESSOR_H
#define TEXTPROCESSOR_H

#include <QMap>
#include <QString>

class TextProcessor {
public:
    TextProcessor(int minWordLength = 3, int maxWordLength = 32);

    QMap<QString, int> ProcessTextFile(const QString &filePath) const;

private:
    int m_minWordLength;
    int m_maxWordLength;
};

#endif // TEXTPROCESSOR_H
