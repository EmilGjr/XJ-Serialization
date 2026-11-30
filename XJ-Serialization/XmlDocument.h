#pragma once
#include "DocumentEntity.h"
#include <string>
#include <iostream>

class XmlDocument : public DocumentEntity {
public:
    // Конструктори
    XmlDocument();
    XmlDocument(const std::string& id, const std::string& title);

    // Полиморфно изпълнение на чистия виртуален метод
    void printDetails() const override;

    // Специфична сериализация за XML
    std::string toXmlString() const;

    // Десериализация: създава обект от XML низ
    static XmlDocument fromXmlString(const std::string& xmlStr);

    // Cereal сериализация на базовия клас
    template <class Archive>
    void serialize(Archive& ar) {
        ar(cereal::make_nvp("DocumentEntity", cereal::base_class<DocumentEntity>(this)));
    }
};