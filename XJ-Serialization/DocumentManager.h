#pragma once
#include "DocumentEntity.h"
#include <vector>
#include <memory>
#include <string>
#include <iostream>

class DocumentManager {
private:
    std::vector<std::unique_ptr<DocumentEntity>> documents;// Масив за обектите
    std::string storageFile;

public:
    // Конструктори
    DocumentManager();
    explicit DocumentManager(const std::string& fileName);

    void addDocument(std::unique_ptr<DocumentEntity> doc);
    void printAll() const;
    void sortDocuments();
    void saveToFile() const;
    void loadFromFile();

    // Сложна функция за филтриране
    template <typename Predicate>
    void filterDocuments(Predicate pred) const {
        for (const auto& doc : documents) {
            if (pred(*doc)) {
                std::cout << *doc << "\n";
            }
        }
    }

    // Сравнителен анализ по подадено ID на документ
    void runComparativeAnalysis(const std::string& targetId, int testIterations = 1000) const;

    // Серелиазация на целия файл с cereal
    void serializeAllToJsonFile(const std::string& filename = "cereal_documents.json") const;
    void serializeAllToXmlFile(const std::string& filename = "cereal_documents.xml") const;
};