#include "DocumentManager.h"

#include "JsonDocument.h"
#include "XmlDocument.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <thread>

#include <cereal/archives/json.hpp>
#include <cereal/archives/xml.hpp>
#include <cereal/types/memory.hpp>
#include <cereal/types/polymorphic.hpp>
#include <cereal/types/vector.hpp>

namespace {
    //Даните необходими на Cereal
    struct SerializedDocEntry {
        std::string type;
        const DocumentEntity* entity;

        template <class Archive>
        void save(Archive& ar) const {
            ar(
                cereal::make_nvp("type", type),
                cereal::make_nvp("id", entity->getId()),
                cereal::make_nvp("title", entity->getTitle()),
                cereal::make_nvp("author", entity->getAuthor()),
                cereal::make_nvp("date", entity->getDate()),
                cereal::make_nvp("status", entity->getStatus()),
                cereal::make_nvp("version", entity->getVersion())
            );
        }
    };

    //Създаваме масив от структури
    std::vector<SerializedDocEntry> buildEntries(
        const std::vector<std::unique_ptr<DocumentEntity>>& docs) {
        std::vector<SerializedDocEntry> entries; //Създаваме масива
        entries.reserve(docs.size()); //Определяме големината му
        for (const auto& doc : docs) {
            const auto* isJson = dynamic_cast<const JsonDocument*>(doc.get());
            entries.push_back(SerializedDocEntry{
                isJson != nullptr ? "JSON" : "XML",
                doc.get()
            });
        }
        return entries;
    }
}

//Cereal сериализация в JSON
void DocumentManager::serializeAllToJsonFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не може да се отвори файл за JSON запис: " + filename);
    }

    const auto entries = buildEntries(documents);//Масив от струк
    {
        cereal::JSONOutputArchive archive(file);//Локален обект
        archive(cereal::make_nvp("documents", entries));//Задаваме име на масива, Cereal обхожда елементите, форматира и запазва във файла
    }

    std::cout << "Успешно сериализирани " << documents.size()
        << " обекта в постоянен JSON файл: " << filename << "\n";
}

//Cereal сериализация в Xml
void DocumentManager::serializeAllToXmlFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не може да се отвори файл за XML запис: " + filename);
    }

    const auto entries = buildEntries(documents);
    {
        cereal::XMLOutputArchive archive(file);
        archive(cereal::make_nvp("documents", entries));
    }

    std::cout << "Успешно сериализирани " << documents.size()
        << " обекта в постоянен XML файл: " << filename << "\n";
}

namespace {
    //Помощна функция за сглобяване на обекта
    std::string extractField(const std::string& json, const std::string& key) {
        const std::string searchKey = "\"" + key + "\": \"";//Търсим по параметър в низа на обекта
        const size_t startPosition = json.find(searchKey);//Запазваме началния индекс на ключа
        if (startPosition == std::string::npos) {
            return "";
        }

        const size_t valueStart = startPosition + searchKey.length();//Намираме началния индекс на самата стойност(прескачаме ключа)
        const size_t valueEnd = json.find('"', valueStart);//Намираме крайния индекс на стойността
        if (valueEnd == std::string::npos) {
            return "";
        }

        return json.substr(valueStart, valueEnd - valueStart);//Изрязва и връща само стойността
    }

    //Помощна функция за извличане на обект
    std::vector<std::string> extractObjects(const std::string& json) {
        std::vector<std::string> objects;
        size_t objectStart = std::string::npos;
        int depth = 0;//Следим след кои къдрави скоби сме

        for (size_t i = 0; i < json.length(); ++i) {
            if (json[i] == '{') {//Търсим отварящата скоба 
                ++depth;
                if (depth == 2) {
                    objectStart = i;//Запомняме началото на обекта
                }
            }
            else if (json[i] == '}') {//Търсим затварящата се скоба на обекта
                if (depth == 2 && objectStart != std::string::npos) {//Проверяваме дали сме накрая на документа
                    objects.push_back(json.substr(objectStart, i - objectStart + 1));//Отрязваме целия обект
                    objectStart = std::string::npos;//Задаваме като празно
                }
                --depth;
                if (depth < 0) {
                    throw std::runtime_error("Невалиден формат на documents.json.");
                }
            }
        }

        if (depth != 0) {
            throw std::runtime_error("Невалиден формат на documents.json.");
        }

        return objects;
    }
}

DocumentManager::DocumentManager() : DocumentManager("documents.json") {}

//Конструктор
DocumentManager::DocumentManager(const std::string& fileName)
    : storageFile(fileName) {
    std::ifstream input(storageFile);
    if (input.good()) {
        input.close();
        loadFromFile();
        return;
    }

    documents.push_back(std::make_unique<JsonDocument>("DOC-002", "Net Project analyzed"));
    documents.push_back(std::make_unique<XmlDocument>("DOC-001", "Enterprise Data Schema"));
    documents.push_back(std::make_unique<JsonDocument>("DOC-003", "Microservices Config"));
    saveToFile();
}

//Добавяме обекта в масива
void DocumentManager::addDocument(std::unique_ptr<DocumentEntity> doc) {
    if (doc) {
        documents.push_back(std::move(doc));
    }
}

// Запазване на файла
void DocumentManager::saveToFile() const {
    std::ofstream output(storageFile, std::ios::trunc);
    if (!output) {
        throw std::runtime_error("Файлът не може да бъде отворен за запис: " + storageFile);
    }

    output << "{\n  \"documents\": [\n";
    for (size_t i = 0; i < documents.size(); ++i) {
        const DocumentEntity& document = *documents[i];
        const auto* jsonDocument = dynamic_cast<const JsonDocument*>(&document); // Проверяваме в паметта как е записан обекта
        const std::string type = jsonDocument != nullptr ? "JSON" : "XML";

        output << "    {\n"
            << "      \"type\": \"" << type << "\",\n"
            << "      \"id\": \"" << document.getId() << "\",\n"
            << "      \"title\": \"" << document.getTitle() << "\",\n"
            << "      \"author\": \"" << document.getAuthor() << "\",\n"
            << "      \"date\": \"" << document.getDate() << "\",\n"
            << "      \"status\": \"" << document.getStatus() << "\",\n"
            << "      \"version\": \"" << document.getVersion() << "\"\n"
            << "    }" << (i + 1 < documents.size() ? "," : "") << "\n";
    }
    output << "  ]\n}\n";
}

//Вдигаме обектите в паметта
void DocumentManager::loadFromFile() {
    std::ifstream input(storageFile);
    if (!input) {
        throw std::runtime_error("Файлът не може да бъде отворен за четене: " + storageFile);
    }

    std::stringstream buffer;
    buffer << input.rdbuf(); //Прехвърляме файла в буфер
    const std::vector<std::string> objects = extractObjects(buffer.str());//Превръщаме всеки обект в низ и го записваме в масива
    if (objects.empty()) {
        throw std::runtime_error("Файлът " + storageFile + " не съдържа документи.");
    }

    std::vector<std::unique_ptr<DocumentEntity>> loadedDocuments;
    for (const std::string& object : objects) {
        //Чист JSON низ готов за форматиране
        const std::string type = extractField(object, "type");
        const std::string jsonData = "{\n"
            "  \"id\": \"" + extractField(object, "id") + "\",\n"
            "  \"title\": \"" + extractField(object, "title") + "\",\n"
            "  \"author\": \"" + extractField(object, "author") + "\",\n"
            "  \"date\": \"" + extractField(object, "date") + "\",\n"
            "  \"status\": \"" + extractField(object, "status") + "\",\n"
            "  \"version\": \"" + extractField(object, "version") + "\"\n"
            "}";

        JsonDocument parsed = JsonDocument::fromJsonString(jsonData);//Попълва JSON обекта
        if (type == "JSON") {
            loadedDocuments.push_back(std::make_unique<JsonDocument>(parsed));//Копираме и подаваме в масива
        }
        else if (type == "XML") {
            //Попълва XML обект
            auto xmlDocument = std::make_unique<XmlDocument>(parsed.getId(), parsed.getTitle());
            xmlDocument->setAuthor(parsed.getAuthor());
            xmlDocument->setDate(parsed.getDate());
            xmlDocument->setStatus(parsed.getStatus());
            xmlDocument->setVersion(parsed.getVersion());
            loadedDocuments.push_back(std::move(xmlDocument));//Местим в масива
        }
        else {
            throw std::runtime_error("Непознат тип документ във файла: " + type);
        }
    }

    documents = std::move(loadedDocuments);
}

void DocumentManager::printAll() const {
    for (const auto& doc : documents) {
        doc->printDetails();
        std::cout << *doc << "\n-------------------------\n";
    }
}

void DocumentManager::sortDocuments() {
    std::sort(documents.begin(), documents.end(),
        [](const std::unique_ptr<DocumentEntity>& a, const std::unique_ptr<DocumentEntity>& b) {
            return *a < *b;//използваме предефиниран оператор
        });
}

//Двунишково паралелно сериализиране, десериализиране
void DocumentManager::runComparativeAnalysis(const std::string& targetId, int testIterations) const {
    if (documents.empty()) {
        throw std::runtime_error("Колекцията е празна! Добавете документи преди анализа.");
    }
    // Търсим обекта по id и запазваме указателя
    const DocumentEntity* sample = nullptr;
    for (const auto& doc : documents) {
        if (doc->getId() == targetId) {
            sample = doc.get();
            break;
        }
    }

    if (!sample) {
        throw std::runtime_error("Не е намерен документ с ID: " + targetId);
    }

    // Копираме стойностите безопасно, за да работят нишките независимо
    const std::string id = sample->getId();
    const std::string title = sample->getTitle();
    const std::string author = sample->getAuthor();
    const std::string date = sample->getDate();
    const std::string status = sample->getStatus();
    const std::string version = sample->getVersion();

    std::string serializedJson;
    std::string serializedXml;
    long long jsonSerTime = 0;
    long long xmlSerTime = 0;

    // Стартираме две нишки едновременно: една за JSON, една за XML (сериализираме)
    auto parallelStart = std::chrono::high_resolution_clock::now();

    std::thread jsonThread([&]() {
        auto startJsonSer = std::chrono::high_resolution_clock::now();// Записваме началния момент
        for (int i = 0; i < testIterations; ++i) {
            JsonDocument tempJson(id, title); // Временен обект
            tempJson.setAuthor(author);
            tempJson.setDate(date);
            tempJson.setStatus(status);
            tempJson.setVersion(version);
            serializedJson = tempJson.toJsonString(); //Форматираме
        }
        auto endJsonSer = std::chrono::high_resolution_clock::now(); // Засичаме крайния момент
        jsonSerTime = std::chrono::duration_cast<std::chrono::microseconds>(endJsonSer - startJsonSer).count(); // Птесмятаме продължителността, превръщаме го в микросекунди
    });

    std::thread xmlThread([&]() {
        auto startXmlSer = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < testIterations; ++i) {
            XmlDocument tempXml(id, title);
            tempXml.setAuthor(author);
            tempXml.setDate(date);
            tempXml.setStatus(status);
            tempXml.setVersion(version);
            serializedXml = tempXml.toXmlString();
        }
        auto endXmlSer = std::chrono::high_resolution_clock::now();
        xmlSerTime = std::chrono::duration_cast<std::chrono::microseconds>(endXmlSer - startXmlSer).count();
    });

    // Изчакваме и двете нишки да приключат
    jsonThread.join();
    xmlThread.join();

    auto parallelEnd = std::chrono::high_resolution_clock::now();
    auto totalParallelSerTime = std::chrono::duration_cast<std::chrono::microseconds>(parallelEnd - parallelStart).count();

    // Записване на файловете на диска
    std::ofstream jsonFile("output_test.json", std::ios::binary);
    jsonFile << serializedJson;
    size_t jsonFileSize = static_cast<size_t>(jsonFile.tellp()); // Измерване на размер в байтове
    jsonFile.close();

    std::ofstream xmlFile("output_test.xml", std::ios::binary);
    xmlFile << serializedXml;
    size_t xmlFileSize = static_cast<size_t>(xmlFile.tellp());
    xmlFile.close();

    // Обратно прочитане на файловете
    std::ifstream inJson("output_test.json");
    std::stringstream jsonBuffer;
    jsonBuffer << inJson.rdbuf(); // Четем файла със сериализацията
    const std::string fileJsonContent = jsonBuffer.str(); // Превръщаме в низ

    std::ifstream inXml("output_test.xml");
    std::stringstream xmlBuffer;
    xmlBuffer << inXml.rdbuf();
    const std::string fileXmlContent = xmlBuffer.str();

    long long jsonDeserTime = 0;
    long long xmlDeserTime = 0;

    auto deserStart = std::chrono::high_resolution_clock::now(); //Засичаме начално време

    //Пускаме две нижки едновременно за десериализация
    std::thread jsonDeserThread([&]() {
        auto startJsonDeser = std::chrono::high_resolution_clock::now(); //Начално време за нижката
        for (int i = 0; i < testIterations; ++i) {
            JsonDocument parsed = JsonDocument::fromJsonString(fileJsonContent); //Възстановяваме обекта
        }
        auto endJsonDeser = std::chrono::high_resolution_clock::now(); //Крайно време за нижката
        jsonDeserTime = std::chrono::duration_cast<std::chrono::microseconds>(endJsonDeser - startJsonDeser).count(); //Пресмятаме продължителността
    });

    std::thread xmlDeserThread([&]() {
        auto startXmlDeser = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < testIterations; ++i) {
            XmlDocument parsed = XmlDocument::fromXmlString(fileXmlContent);
        }
        auto endXmlDeser = std::chrono::high_resolution_clock::now();
        xmlDeserTime = std::chrono::duration_cast<std::chrono::microseconds>(endXmlDeser - startXmlDeser).count();
    });

    //Изчакваме нижките да приключат
    jsonDeserThread.join();
    xmlDeserThread.join();

    auto deserEnd = std::chrono::high_resolution_clock::now(); //Крайно време и за двете нижки
    auto totalParallelDeserTime = std::chrono::duration_cast<std::chrono::microseconds>(deserEnd - deserStart).count(); //Пресмятаме общото на нижките
    
    //Изваждане на конзолата
    std::cout << "\n====================================================================\n";
    std::cout << "  СРАВНЕНИЕ ПО ЧЕТИМОСТ\n";
    std::cout << "====================================================================\n";
    std::cout << "JSON представяне:\n" << serializedJson << "\n\n";
    std::cout << "XML представяне:\n" << serializedXml << "\n\n";
    std::cout << "И двата формата представят едни и същи полета на документа.\n";

    std::cout << "\n====================================================================\n";
    std::cout << "  СРАВНИТЕЛЕН АНАЛИЗ (2 НИШКИ): XML vs JSON (" << testIterations << " итерации)\n";
    std::cout << "  Тестван документ по ID: " << sample->getId() << ", Заглавие: \"" << sample->getTitle() << "\"\n";
    std::cout << "====================================================================\n";
    std::cout << std::left << std::setw(36) << "Критерий"
        << std::setw(16) << "JSON"
        << std::setw(16) << "XML" << "\n";
    std::cout << "--------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(36) << "Размер на файла (байтове):"
        << std::setw(16) << jsonFileSize
        << std::setw(16) << xmlFileSize << "\n";
    std::cout << std::left << std::setw(36) << "Нишка JSON / XML сериализация (us):"
        << std::setw(16) << jsonSerTime
        << std::setw(16) << xmlSerTime << "\n";
    std::cout << std::left << std::setw(36) << "Нишка JSON / XML десериализация (us):"
        << std::setw(16) << jsonDeserTime
        << std::setw(16) << xmlDeserTime << "\n";
    std::cout << "--------------------------------------------------------------------\n";
    std::cout << "Общо време паралелна сериализация (2 нишки):   " << totalParallelSerTime << " us\n";
    std::cout << "Общо време паралелна десериализация (2 нишки): " << totalParallelDeserTime << " us\n";
    std::cout << "--------------------------------------------------------------------\n";

    //Процентната разлика в размера
    double sizeDiff = xmlFileSize == 0
        ? 0.0
        : (static_cast<double>(xmlFileSize) - static_cast<double>(jsonFileSize))
        / static_cast<double>(xmlFileSize) * 100.0;
    std::cout << "Извод за размера: JSON е с " << std::fixed << std::setprecision(1)
        << sizeDiff << "% по-компактен от XML.\n";
    std::cout << "====================================================================\n";
}
