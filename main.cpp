#include <iostream>
#include <string>
#include "SaveSystem.h"

int main() {
    const std::string file = "save_v1.json";
    std::string line;
    do {
        std::cout << "Loading " + file + " (max version : " << HIGHEST_VERSION << ")" << std::endl;
        LoadResult result = SaveSystem::Load(file);
        if (result.ok) {
            std::cout << result.world.size() << " entities loaded" << std::endl;
            for (const auto& entity : result.world) {
                const Data& d = entity->getData();
                std::cout << "  - " << d.type << " [" << d.ID << "] state=" << d.state
                          << " pos=(" << d.position[0] << "," << d.position[1] << "," << d.position[2] << ")"
                          << " -> refs:" << std::endl;
                for (auto* ref : entity->getReferences()) {
                    std::cout << " " << ref->getData().ID << std::endl;
                }
            }
            SaveSystem::Save("demo_save.json", result.world);
            std::cout << "resaving file for demo" << std::endl;
        }
        else {
            std::cout << "Failed to load" << std::endl;
        }
        std::cout << "update file, then write anything to reload" << std::endl;
    }
    while (std::getline(std::cin, line));
    return 0;
}
