//
// Created by Aidan on 12/30/2026.
//

#pragma once
#include "../engine/resource/ResourceManager.h"
#include "../engine/resource/textures/SpriteSheet.h"

struct Fields {
    std::vector<std::string> field_types;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Fields, field_types)
};

struct Awnings {
    std::unordered_map<std::string, std::string> awnings;

    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Awnings, awnings)
};

inline std::string getAwning(DataManager& manager, const std::string& fieldType) {
    const auto& awnings = manager.getJson("field_awning").get<Awnings>().awnings;

    const auto awningType = awnings.find(fieldType);
    if (awningType == awnings.end()) throw std::runtime_error("Background.h: Awning not found for: " + fieldType);
    return awningType->second;
}

struct Background {
    ResourceManager& manager;
    SpriteSheet field;
    SpriteSheet awning;
    PlayerUniform uniform;

    explicit Background(ResourceManager& manager, const std::string& fieldType = "TRAINING"): manager(manager), field(manager.getAtlas(), "spritesheets/fields.png", fieldType),
    awning(manager.getAtlas(), "spritesheets/fields.png", getAwning(manager.getData(), fieldType)), uniform(manager.getData()) {
        field.setupTexture();
        field.setPosition(field.getPosition() + sf::Vector2f{0, 32});
        awning.setupTexture();
        uniform.randomTeam();
    }

    void randomField() {
        std::mt19937 rng(std::random_device{}());
        const auto& fields = manager.getData().getJson("field_types").get<Fields>().field_types;
        std::uniform_int_distribution<size_t> typeDist(0, fields.size() - 1);

        const auto fieldType = fields[typeDist(rng)];
        field.setState(fieldType);
        field.setupTexture();
        field.setPosition(field.getPosition() + sf::Vector2f{0, 32});
        awning.setState(getAwning(manager.getData(), fieldType));
        awning.setupTexture();

        uniform.randomTeam();
    }

    void render(sf::RenderTarget& target) const {
        field.render(target, manager.getShaders().playerMaskShader(uniform));
        awning.render(target, manager.getShaders().playerMaskShader(uniform));
    }
};
