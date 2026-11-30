#include "DocumentEntity.h"
#include <iostream>

// Дефаултен конструктор
DocumentEntity::DocumentEntity() : id("xxxx"), title("Untitled"), author("Uknown"), date("2026-0-0"), status("Uknown"), version("1.0") {}

// Параматезиран конструктор
DocumentEntity::DocumentEntity(const std::string& entityId,const std::string& entityTitle) {
    setId(entityId);
    setTitle(entityTitle);
    setAuthor("Admin");
    setDate("2026-10-20");
    setStatus("Draft");
    setVersion("1,0");
}

// Accessors
std::string DocumentEntity::getId() const {
    return id;
}

std::string DocumentEntity::getTitle() const {
    return title;
}

std::string DocumentEntity::getAuthor() const {
    return author;
}

std::string DocumentEntity::getDate() const {
    return date;
}

std::string DocumentEntity::getStatus() const {
    return status;
}

std::string DocumentEntity::getVersion() const {
    return version;
}


// Mutators
void DocumentEntity::setId(const std::string& newId) {
    if (!newId.empty()) {
        id = newId;
    }
    else {
        std::cout << "Error: ID cannot be empty!\n";
    }
}

void DocumentEntity::setTitle(const std::string& newTitle) {
    if (!newTitle.empty()) {
        title = newTitle;
    }
    else {
        std::cout << "Error: Title cannot be empty!\n";
    }
}

void DocumentEntity::setAuthor(const std::string& newAuthor) {
    if (!newAuthor.empty()) {
        author = newAuthor;
    }
    else {
        std::cout << "Error: Title cannot be empty!\n";
    }
}

void DocumentEntity::setDate(const std::string& newDate) {
    if (!newDate.empty()) {
        date = newDate;
    }
    else {
        std::cout << "Error: Date cannot be empty!\n";
    }
}

void DocumentEntity::setStatus(const std::string& newStatus) {
    if (newStatus == "Draft" || newStatus == "Review" || newStatus == "Published") {
        status = newStatus;
    }
    else {
        std::cout << "Error, invalid document status.\n";
    }
}

void DocumentEntity::setVersion(const std::string& newVersion) {
    if (!newVersion.empty()) {
        version = newVersion;
    }
    else {
        std::cout << "Error: Version cannot be empty!\n";
    }
}

//Имплементиране на оператора за изваждане на обекти
std::ostream& operator<<(std::ostream& os, const DocumentEntity& entity) {
    os << "Document ID: " << entity.getId()
        << ", Title: " << entity.getTitle()
        << ", Author: " << entity.getAuthor()
        << ", Status: " << entity.getStatus()
        << ", Version: " << entity.getVersion();
    return os;
}

//Имплементиране на оператора за сравнение
bool DocumentEntity::operator<(const DocumentEntity& other) const {
    return this->id < other.id;
}