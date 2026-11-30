#pragma once
#include <iostream>
#include <string>

#include <cereal/cereal.hpp>

// Абстрактен базов клас
class DocumentEntity {
private:
    std::string id;     
    std::string title; 
    std::string author;
    std::string date;
    std::string status;
    std::string version;

public:
    // Конструктори
    DocumentEntity();
    DocumentEntity(const std::string& entityId, const std::string& entityTitle);

    // Деструктори
    virtual ~DocumentEntity() = default;

    // Get-methods (Accessors) for encapsulated data
    std::string getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getDate() const;
    std::string getStatus() const;
    std::string getVersion() const;

    //Mutators
    void setId(const std::string& entityId);
    void setTitle(const std::string& entityTitle);
    void setAuthor(const std::string& entityAuthor);
    void setDate(const std::string& entityDate);
    void setStatus(const std::string& entityStatus);
    void setVersion(const std::string& entityVersion);

    //Принтира определени полета
    virtual void printDetails() const = 0;

    //Оператор за изваждане на обек
    friend std::ostream& operator<<(std::ostream& os, const DocumentEntity& entity);

    // Оператор за сравнение по id (необходимо за std::sort и търсене)
    bool operator<(const DocumentEntity& other) const;

    // Метод за сериализация с cereal (NVP прави таговете четими в JSON и XML)
    template <class Archive>
    void serialize(Archive& ar) {
        ar(
            cereal::make_nvp("id", id),
            cereal::make_nvp("title", title),
            cereal::make_nvp("author", author),
            cereal::make_nvp("date", date),
            cereal::make_nvp("status", status),
            cereal::make_nvp("version", version)
        );
    }
};