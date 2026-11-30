#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include "JsonDocument.h"
#include "XmlDocument.h"
#include "DocumentManager.h"

namespace {
    std::string readRequiredText(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string value;
            std::getline(std::cin, value);
            if (!value.empty()) {
                return value;
            }
            std::cout << "Стойността не може да бъде празна. Опитайте отново.\n";
        }
    }

    int readInteger(const std::string& prompt, int minimum, int maximum) {
        while (true) {
            std::cout << prompt;
            int value;
            if (std::cin >> value && value >= minimum && value <= maximum) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }

            std::cout << "Моля, въведете цяло число между " << minimum << " и " << maximum << ".\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    //Добавяне на документ
    void addDocumentFromInput(DocumentManager& manager) {
        const int format = readInteger("Формат (1 - JSON, 2 - XML): ", 1, 2);
        const std::string id = readRequiredText("ID: ");
        const std::string title = readRequiredText("Заглавие: ");
        const std::string author = readRequiredText("Автор: ");
        const std::string date = readRequiredText("Дата: ");
        const std::string status = readRequiredText("Статус (Draft, Review или Published): ");
        const std::string version = readRequiredText("Версия: ");

        std::unique_ptr<DocumentEntity> document;
        if (format == 1) {//Избираме вида
            document = std::make_unique<JsonDocument>(id, title);//Създаваме документ
        }
        else {
            document = std::make_unique<XmlDocument>(id, title);
        }

        document->setAuthor(author);
        document->setDate(date);
        document->setStatus(status);
        document->setVersion(version);


        if (document->getStatus() != status) {
            throw std::invalid_argument(
                "Невалиден статус. Използвайте Draft, Review или Published.");
        }

        manager.addDocument(std::move(document));//Прехвърляме собствеността на указателя
        manager.saveToFile();
        std::cout << "Документът е добавен и записан в documents.json.\n";
    }

    void printMenu() {
        std::cout << "\n========== МЕНЮ ==========\n"
            << "1. Покажи всички документи\n"
            << "2. Добави документ\n"
            << "3. Сортирай по ID\n"
            << "4. Запиши документите\n"
            << "5. Сравни JSON и XML\n"
            << "6. Филтрирай по статус\n"
            << "7. Сериализирай всички в JSON\n"
            << "8. Сериализирай всички в XML\n"
            << "9. Изход\n"
            << "===========================\n";
    }
}

int main() {
    std::system("chcp 65001 > nul");

    try {
        DocumentManager manager("documents.json");
        bool running = true;

        while (running) {
            printMenu();
            const int choice = readInteger("Изберете операция: ", 1, 9);

            switch (choice) {
            case 1://Покажи всички документи
                manager.printAll();
                break;
            case 2://Добави документ
                addDocumentFromInput(manager);
                break;
            case 3://Сортирай по ID
                manager.sortDocuments();
                manager.saveToFile();
                std::cout << "Документите са сортирани по ID.\n";
                manager.printAll();
                break;
            case 4://Запиши документите
                manager.saveToFile();
                std::cout << "Документите са записани в documents.json.\n";
                break;
            case 5: {//Сравни JSON и XML
                const std::string id = readRequiredText("ID на документ за анализ: ");
                const int iterations = readInteger(
                    "Брой итерации (1-100000): ", 1, 100000);
                manager.runComparativeAnalysis(id, iterations);
                break;
            }
            case 6: {//Филтрирай по статус
                const std::string targetStatus = readRequiredText("Филтрирай по статус (Draft, Review, Published):");
                std::cout << "\n--- Резултати от филтрирането ---\n";
                manager.filterDocuments([targetStatus](const DocumentEntity& doc) {
                    return doc.getStatus() == targetStatus;
                });
                break;
            }
            case 7://Сериализирай всички в JSON
                manager.serializeAllToJsonFile("cereal_documents.json");
                break;
            case 8://Сериализирай всички в XML
                manager.serializeAllToXmlFile("cereal_documents.xml");
                break;
            case 9://Изход
                manager.saveToFile();
                running = false;
                std::cout << "Данните са записани. До скоро!\n";
                break;
            default:
                break;
            }
        }

    }
    catch (const std::exception& ex) {
        std::cerr << "[Грешка] " << ex.what() << "\n";
    }

    return 0;
}