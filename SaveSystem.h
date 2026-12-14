//
// Created by sushi on 07/12/2026.
//

#ifndef SNAPSHOTV2_SAVESYSTEM_H
#define SNAPSHOTV2_SAVESYSTEM_H
#include <string>
#include "nlohmann/json.hpp"
#include "Entities.h"

using json = nlohmann::json;

using World = std::vector<std::unique_ptr<Entities>>;

struct LoadResult {
    std::string message;
    bool ok = false;
    World world;
};


class SaveSystem {

    public:
    static bool Save(const std::string &filepath, const World& world);

    static LoadResult Load(const std::string &filepath);

    static void UpdateV1toV2(json& data);
};


#endif //SNAPSHOTV2_SAVESYSTEM_H
