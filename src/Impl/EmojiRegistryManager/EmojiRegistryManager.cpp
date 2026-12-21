#include "EmojiRegistryManager.hpp"
#include <ranges>

using namespace CustomEmotes::Impl;
using namespace CustomEmotes;
using namespace geode::prelude;

EmoteRegistryManager::EmoteRegistryManager() {
    log::debug("cloning unmodified vanilla EmojiRegistry");
    this->m_unmodifiedVanillaRegistry = geode::EmojiRegistry::vanillaEmojis().clone();
}

//note: strings are pre-lowered by callers. thanks :3
Result<> EmoteRegistryManager::RegisterEmojiToAllLabels(std::string name, std::string frameName) {
    if (this->m_registeredEmojis.contains(name))
        return Err("emote already exists");


    //utf8 -> utf32
    auto convertRes = geode::utils::string::utf8ToUtf32(name);
    if (convertRes.isErr()) return Err("could not convert emote name to utf32: {}", convertRes.unwrapErr());

    auto key = std::move(convertRes.unwrap());
    key.insert(key.begin(), U':');
    key.push_back(U':');

    EmoteEntry entry {
        .registryKey = std::move(key),
        .frameName = std::move(frameName)
    };

    auto [it, _] = this->m_registeredEmojis.emplace(std::move(name), std::move(entry));

    //add to label's registry
    auto& registry = const_cast<geode::EmojiRegistry&>(geode::EmojiRegistry::vanillaEmojis());
    registry.insert(it->second.registryKey, it->second.frameName);

    return Ok();
}

bool EmoteRegistryManager::RegistryWithNameExists(const std::string& modID, const std::string& containerName) const {
    const auto it = this->m_modRegistries.find(modID);
    if (it == this->m_modRegistries.end()) return false;

    return it->second.contains(containerName);
}

CustomEmojiRegistry* EmoteRegistryManager::StoreRegistryForMod(const std::string modID, CustomEmojiRegistry registry) {
    this->m_modRegistries.try_emplace(modID);
    auto& regContainer = this->m_modRegistries.at(modID);

    auto [it, _] = regContainer.emplace(registry.GetName(), std::move(registry));
    return &(it->second);
}

const std::vector<CustomEmojiRegistry*> EmoteRegistryManager::GetAllRegistriesForMod(const std::string& modID) {
    if (!this->m_modRegistries.contains(modID))
        return {};

    auto& regContainer = this->m_modRegistries.at(modID);
    std::vector<CustomEmojiRegistry*> out {};
    out.reserve(regContainer.size());

    const auto vals = regContainer | std::views::values | std::views::transform([](auto& v) -> CustomEmojiRegistry* {
        return &v;
    });

    out.assign(vals.begin(), vals.end());
    return out;
}

Result<const EmoteEntry&> EmoteRegistryManager::StorageDataForEmoteName(const std::string& name) const {
    const auto it = this->m_registeredEmojis.find(name);
    if (it == this->m_registeredEmojis.end())
        return Err("emote with utf-8 name '{}' not found in registry", name);

    return Ok(it->second);
}

//this way avoids unnecessary re-hashing.
Result<CustomEmojiRegistry*> EmoteRegistryManager::CustomEmojiRegistryByName(const std::string& modID, const std::string& containerName) {
    const auto it1 = this->m_modRegistries.find(modID);
    if (it1 == this->m_modRegistries.end()) return Err("mod '{}' has no custom registries!", modID);

    auto& regContainer = it1->second;
    const auto it2 = regContainer.find(containerName);
    if (it2 == regContainer.end()) return Err("custom registry '{}' for mod '{}' does not exist!", containerName, modID);

    return Ok(&(it2->second));
}


/*
 * TODO:
 * - remove this comment
 * - test all of this
 * - any other extended compat stuff u think of
 * - remove emotes disabling
 * - fix or nuke duplicate emojis (your choice)
 * - finish docs
 */