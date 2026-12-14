//
// Created by sushi on 07/12/2026.
//

#ifndef SNAPSHOTV2_ENTITIES_H
#define SNAPSHOTV2_ENTITIES_H
#include <array>
#include <random>
#include <string>
#include <vector>

#include "nlohmann/json.hpp"
using json = nlohmann::json;

//JSON SAVE INFOS
inline int HIGHEST_VERSION = 2;
//---------JSON NAMEFIELDS
inline std::string FORMAT = "format";
inline std::string ITEMS = "entities";
inline std::string IDENTITY = "id";
inline std::string TYPE = "type";
inline std::string POSITION = "position";
inline std::string STATE = "state";
inline std::string REFERENCES = "references";

struct Data {
    std::string ID;
    std::string type;
    std::array<float, 3> position = {0,0,0};
    unsigned int state = 0;
    std::vector<std::string> references = {};
};

//Toutes les sous-classes
inline std::vector<std::string> Subclasses = {"Chest", "Key", "Door"};

inline unsigned char randomCharacter()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> index(0, 15);
    char hex[] = {'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
    return hex[index(gen)];
}

inline std::string GenerateID(int len) {
    std::string id;
    for (auto i = 0; i < len; i++) {
        const auto rc = randomCharacter();
        id += rc;
    }
    return id;
}

void to_json(json& j, const Data& data);
void from_json(const json& j, Data& data);

class Entities {
protected:
    Data data;
    std::vector<Entities*> references;

    public:
    Entities();
    virtual ~Entities();

    Data& getData();

    std::vector<Entities*> getReferences();
    void AddReference(Entities* entity);
    void ConvertReferencesToData();

    void Init();
    void OnLoadInit(Data data);
};


#endif //SNAPSHOTV2_ENTITIES_H
