//
// Created by sushi on 07/12/2026.
//

#include "SaveSystem.h"

#include <fstream>
#include <iostream>
#include "EntitiesClass/Entities_Chest.h"
#include "EntitiesClass/Entities_Key.h"


namespace {

    std::unique_ptr<Entities> Create(const std::string &type) {
        //on check si le type de l'objet existe
        if (std::find(std::begin(Subclasses), std::end(Subclasses), type) == Subclasses.end()) {
            std::cerr << "Type of object is invalid : " + type << std::endl;
            return nullptr;
        }

        //TODO : automatiser ?
        if (type == "Chest") return std::make_unique<Entities_Chest>();
        if (type == "Key") return std::make_unique<Entities_Key>();
        //... continuer avec autres type au fur et à mesure
        return nullptr;
    }

    LoadResult Fail(const std::string &msg) {
        LoadResult r;
        r.message = msg;
        std::cerr << msg << std::endl;
        return r;
    }

}

bool SaveSystem::Save(const std::string &filepath, const World& world) {
    try {
        //on crée les data de toutes les entités sauvegardables
        json entities = json::array();
        for (auto& ent : world) {
            ent->ConvertReferencesToData();
            entities.push_back(json(ent->getData()));
        }
        //------------------definition du format-----------ajout de tout les entities
        json data = {{FORMAT, HIGHEST_VERSION}, {ITEMS, entities}}; //la data complète avec format + données à sauvegarder

        std::ofstream tmp(filepath + ".tmp", std::ios::trunc); //faire fichier temporaire car si ça plante, on aura réécrit sur une sauvegarde valide qui sera alors perdue
        if (!tmp) {
            std::cerr << "Could not open file " << filepath << std::endl;
            return false;
        }

        tmp << std::setw(4) << data << std::endl;
        tmp.flush();
        if (!tmp) return false;
        tmp.close();

        std::filesystem::rename(filepath + ".tmp", filepath);
        return true;
    }
    catch (std::exception& e) {
        std::cerr << "Save error : " << e.what() << std::endl;
        return false;
    }
}

LoadResult SaveSystem::Load(const std::string &filepath) {
    try {
        std::ifstream in(filepath);

    //On check si le fichier existe / est trouvé
    if (!in) {
        return Fail("Could not open file " + filepath);
    }

    json doc = json::parse(in);

    int version = doc.at(FORMAT).get<int>();

    //On check si les données sont dans une version connue (entre 1 et la version la plus haute connue)
    if (version < 1 || version > HIGHEST_VERSION ) {
        return Fail("version is unknown");
    }

    if (version != HIGHEST_VERSION) {
        //si on update de une version, sinon boucler sur les versions upV1toV2 -> upV2toV3 etc
        UpdateV1toV2(doc);
    }

    const json& entities = doc.at(ITEMS);

    //on check si on a bien un array d'entities
    if (!entities.is_array()) return Fail("entities is not an array");

    //1e passe : on crée toutes les entités
    LoadResult results;
    std::unordered_map<std::string, Entities*> entities_map;
    entities_map.reserve(entities.size());
    for (auto& ent : entities) {
        Data d = ent.get<Data>();
        auto object = Create(d.type);
        if (!object) return Fail("Could not create object");

        //on check si on peut insérer l'ID dans la map, si il existe déjà, elle return fail
        if (!entities_map.emplace(d.ID, object.get()).second) return Fail("ID already exists " + d.ID);

        object->OnLoadInit(d); //func qui initialise obj->data
        results.world.push_back(std::move(object));
    }

    //2e passe : on remet les bons liens
    for (auto& entity : results.world) {
        for (const auto& ref : entity->getData().references) {
            auto found = entities_map.find(ref);
            if (found == entities_map.end()) {
                return Fail("Reference not found");
            }
            entity->AddReference(found->second); //on ajoute le pointeur aux references de l'entity
        }
    }
    results.ok = true;
    return results;
    }

    catch (json::exception& e) {
        return Fail(std::string("JSON error:") + e.what());
    }

    catch (std::exception& e) {
        return Fail(std::string("Error:") + e.what());
    }

}

void SaveSystem::UpdateV1toV2(json &doc) {
    for (auto& entity : doc.at(ITEMS)) {
        entity[IDENTITY] = std::move(entity.at("GUID"));
        entity.erase("GUID"); //Version du format -> on renomme le champ

        if (entity.at(TYPE) == "Chest") {
            entity[STATE] = entity.at(STATE).get<bool>() ? 2 : 1;
        }
        else {
            entity[STATE] = 0;
        }
    }
    doc[FORMAT] = 2;
}
