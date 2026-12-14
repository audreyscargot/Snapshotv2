//
// Created by sushi on 07/12/2026.
//

#include "Entities.h"

static int ID_LENGTH = 15;

void to_json(json& j, const Data &data) {
    j = json{
        {IDENTITY, data.ID},{TYPE, data.type},{POSITION, data.position},{STATE,data.state}, {REFERENCES, data.references},
        };
}

void from_json(const json& j, Data &data) {
    j.at(IDENTITY).get_to(data.ID);
    if (data.ID.empty()) {
        throw std::invalid_argument("ID is empty");
    }
    j.at(TYPE).get_to(data.type);
    j.at(POSITION).get_to(data.position);
    if (j.at(STATE) < 0) { //si state < 0 on renvoie parce qu'il n'existe pas de state négatif
        throw std::invalid_argument("Invalid state");
    }
    j.at(STATE).get_to(data.state);
    j.at(REFERENCES).get_to(data.references);
}

Entities::Entities() = default;
Entities::~Entities() = default;

Data& Entities::getData() {
    return data;
}

std::vector<Entities *> Entities::getReferences() {
    return references;
}

void Entities::AddReference(Entities *entity) {
    if (entity) {
        this->references.push_back(entity);
    }
}

void Entities::ConvertReferencesToData() {
    data.references.clear();
    for (auto* it : references) {
        data.references.push_back(it->getData().ID);
    }
}

void Entities::Init() {
    data.ID = GenerateID(ID_LENGTH);
}

void Entities::OnLoadInit(Data _data) {
    data = std::move(_data);
}
