#include <cereal/types/polymorphic.hpp>
#include "XmlDocument.h"
#include <cereal/types/memory.hpp>
#include <cereal/archives/json.hpp>
#include <cereal/archives/xml.hpp>
#include <stdexcept>

XmlDocument::XmlDocument() : DocumentEntity() {}

// Конструктор
XmlDocument::XmlDocument(const std::string& id, const std::string& title): DocumentEntity(id, title) {}

void XmlDocument::printDetails() const {
    std::cout << "[XML Document] ID: " << getId() << ", Title: " << getTitle() << "\n";
}

// Записваме оебкта в низ с XML формат
std::string XmlDocument::toXmlString() const {
    return "<Document>\n"
        "  <Id>" + getId() + "</Id>\n"
        "  <Title>" + getTitle() + "</Title>\n"
        "  <Author>" + getAuthor() + "</Author>\n"
        "  <Date>" + getDate() + "</Date>\n"
        "  <Status>" + getStatus() + "</Status>\n"
        "  <Version>" + getVersion() + "</Version>\n"
        "</Document>";
}

// Помощна функция за извличане на стойност между XML тагове
std::string extractXmlValue(const std::string& xml, const std::string& tag) {
    std::string openTag = "<" + tag + ">";
    std::string closeTag = "</" + tag + ">";
    size_t start = xml.find(openTag);
    if (start == std::string::npos) return "";
    start += openTag.length();
    size_t end = xml.find(closeTag, start);
    if (end == std::string::npos) return "";
    return xml.substr(start, end - start);
}

// Функция за възтановяване на обекта
XmlDocument XmlDocument::fromXmlString(const std::string& xmlStr) {
    std::string id = extractXmlValue(xmlStr, "Id");
    std::string title = extractXmlValue(xmlStr, "Title");
    if (id.empty() || title.empty()) {
        throw std::runtime_error("Невалиден XML формат при десериализация!");
    }
    XmlDocument doc(id, title);
    doc.setAuthor(extractXmlValue(xmlStr, "Author"));
    doc.setDate(extractXmlValue(xmlStr, "Date"));
    doc.setStatus(extractXmlValue(xmlStr, "Status"));
    doc.setVersion(extractXmlValue(xmlStr, "Version"));
    return doc;
}