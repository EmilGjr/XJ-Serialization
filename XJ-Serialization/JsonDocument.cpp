#include <cereal/types/polymorphic.hpp>
#include "JsonDocument.h"
#include <cereal/types/memory.hpp>
#include <cereal/archives/json.hpp>
#include <cereal/archives/xml.hpp>
#include <stdexcept>

JsonDocument::JsonDocument() : DocumentEntity() {}

// Конструктор
JsonDocument::JsonDocument(const std::string& id, const std::string& title) : DocumentEntity(id, title) {}

void JsonDocument::printDetails() const {
    std::cout << "[JSON Document] ID: " << getId() << ", Title: " << getTitle() << "\n";
}

// Записваме оебкта в низ с JSON формат 
std::string JsonDocument::toJsonString() const {
    return "{\n"
        "  \"id\": \"" + getId() + "\",\n"
        "  \"title\": \"" + getTitle() + "\",\n"
        "  \"author\": \"" + getAuthor() + "\",\n"
        "  \"date\": \"" + getDate() + "\",\n"
        "  \"status\": \"" + getStatus() + "\",\n"
        "  \"version\": \"" + getVersion() + "\"\n"
        "}";
}



// Помощна функция за извличане на стойност по ключ от JSON низ
std::string extractJsonValue(const std::string& json, const std::string& key) {
    std::string searchKey = "\"" + key + "\": \"";
    size_t start = json.find(searchKey);
    if (start == std::string::npos) return "";
    start += searchKey.length();
    size_t end = json.find("\"", start);
    if (end == std::string::npos) return "";
    return json.substr(start, end - start);
}

// Функция за попълване на стойностите на обекта
JsonDocument JsonDocument::fromJsonString(const std::string& jsonStr) {
    std::string id = extractJsonValue(jsonStr, "id");
    std::string title = extractJsonValue(jsonStr, "title");
    if (id.empty() || title.empty()) {
        throw std::runtime_error("Невалиден JSON формат при десериализация!");
    }
    JsonDocument doc(id, title);
    doc.setAuthor(extractJsonValue(jsonStr, "author"));
    doc.setDate(extractJsonValue(jsonStr, "date"));
    doc.setStatus(extractJsonValue(jsonStr, "status"));
    doc.setVersion(extractJsonValue(jsonStr, "version"));
    return doc;
}