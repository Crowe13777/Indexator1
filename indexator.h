#ifndef INDEXATOR_H
#define INDEXATOR_H

#include "config.h"
#include "filewalker.h"
#include "textprocessor.h"
#include "databasehandler.h"

class Indexator {
public:
    Indexator(const Config &config,
              const FileWalker &fileWalker,
              const TextProcessor &textProcessor,
              DatabaseHandler &databaseHandler);

    void StartIndexing();

private:
    Config m_config;
    FileWalker m_fileWalker;
    TextProcessor m_textProcessor;
    DatabaseHandler &m_databaseHandler;
};

#endif // INDEXATOR_H
