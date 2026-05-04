#include "textprocessor.h"
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QDebug>

TextProcessor::TextProcessor(int minWordLength, int maxWordLength)
    : m_minWordLength(minWordLength)
    , m_maxWordLength(maxWordLength) {}

QMap<QString, int> TextProcessor::ProcessTextFile(const QString &filePath) const {
    QMap<QString, int> wordFrequency;
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Не удалось открыть файл:" << filePath;
        return wordFrequency;
    }

    QTextStream in(&file);
    in.setCodec("UTF-8"); // Явно указываем кодировку
    QString text = in.readAll();
    file.close();

    // Очистка текста от лишних символов
    text = text.toLower();
    // Удаляем знаки препинания, оставляем буквы, цифры и пробелы
    text.replace(QRegularExpression("[^\\w\\sа-яёА-ЯЁ]"), " ");
    // Заменяем множественные пробелы на один
    text.replace(QRegularExpression("\\s+"), " ");
    // Удаляем пробелы в начале и конце
    text = text.trimmed();

    QStringList words = text.split(" ", Qt::SkipEmptyParts);

    for (const QString &word : words) {
        int wordLen = word.length();
        // Фильтруем слова по длине
        if (wordLen >= m_minWordLength && wordLen <= m_maxWordLength) {
            wordFrequency[word]++;
        }
    }

    qDebug() << "Обработан файл:" << filePath;
    qDebug() << "  Уникальных слов:" << wordFrequency.size();

    return wordFrequency;
}
