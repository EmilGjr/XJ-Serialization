#pragma once
#include "DocumentEntity.h"
#include <string>
#include <iostream>

class JsonDocument : public DocumentEntity {
public:
    // Конструктори
    JsonDocument();
    JsonDocument(const std::string& id, const std::string& title);

    // Полиморфно изпълнение на чистия виртуален метод
    void printDetails() const override;

    // Специфична сериализация за JSON
    std::string toJsonString() const;


    // Десериализация: създава обект от JSON низ
    static JsonDocument fromJsonString(const std::string& jsonStr);

    // Cereal сериализация на базовия клас
    template <class Archive>
    void serialize(Archive& ar) {
        ar(cereal::make_nvp("DocumentEntity", cereal::base_class<DocumentEntity>(this)));
    }
};