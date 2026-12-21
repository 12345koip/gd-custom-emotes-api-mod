#define GEODE_DEFINE_EVENT_EXPORTS
#include "include/CustomEmojiRegistry.hpp"

#include <ranges>

#include "include/ExtendedCompatibility.hpp"
#include "src/Impl/EmoteRegistryManager/EmoteRegistryManager.hpp"

using namespace CustomEmotes;
using namespace CustomEmotes::Impl;
using namespace geode::prelude;

std::string CustomEmojiRegistry::GetName() const {
    return this->m_name;
}

void CustomEmojiRegistry::RegisterContainer(const CustomEmotesContainer* container) {
    //i cant introduce a private member function :(
    //(well, i can, but... you know. public header and all...)
    const auto registerRange = [this](const auto& emotes) {
        for (const auto* emote: emotes) {
            auto result = this->RegisterEmote(emote);

            if (result.isErr()) {
                log::warn(
                    "could not register custom emote '{}' into custom emoji registry '{}': {}",
                    emote->GetEmoteDef()->m_name, this->m_name, result.unwrapErr()
                );
            }
        }
    };

    registerRange(container->GetAllCustomEmoteDefs());
    registerRange(container->GetAllCustomEmoteAliases());
}

Result<CustomEmojiRegistry*> CustomEmojiRegistry::FromContainer(const CustomEmotesContainer* container, const Mod* mod) {
    auto registryRes = CustomEmojiRegistry::create(container->GetName().data(), mod);
    if (!registryRes.isOk()) return registryRes;

    auto* registry = registryRes.unwrap();
    registry->RegisterContainer(container);

    return Ok(registry);
}

Result<CustomEmojiRegistry*> CustomEmojiRegistry::create(std::string name, const Mod* mod) {
    auto* registryManager = EmoteRegistryManager::GetSingleton();

    if (registryManager->RegistryWithNameExists(mod->getID(), name))
        return Err("registry with name '{}' already exists for mod '{}'", name, mod->getName());

    CustomEmojiRegistry registry (std::move(name), registryManager->GetUnmodifiedVanillaRegistry());
    auto* ptr = registryManager->StoreRegistryForMod(mod->getID(), std::move(registry));

    return Ok(ptr);
}

Result<> CustomEmojiRegistry::RegisterEmote(const CustomEmoteDef* emote) {
    const auto* registryManager = EmoteRegistryManager::GetSingleton();
    const char* emoteName = emote->GetEmoteDef()->m_name;

    auto storageDataRes = registryManager->StorageDataForEmoteName(emoteName);
    if (storageDataRes.isErr())
        return Err(std::move(storageDataRes).unwrapErr());

    const auto& [registryKey, frameName] = storageDataRes.unwrap();

    if (this->contains(registryKey))
        return Err("emote with name '{}' already exists in CustomEmojiRegistry '{}'", emoteName, this->m_name);

    this->insert(registryKey, frameName);
    return Ok();
}


//non-members.

Result<CustomEmojiRegistry*> CustomEmotes::GetCustomEmojiRegistryByName(const std::string& modID, const std::string& name) {
    return EmoteRegistryManager::GetSingleton()->CustomEmojiRegistryByName(modID, name);
}

const std::vector<CustomEmojiRegistry*> ExtendedCompatibility::GetAllCustomEmojiRegistriesForMod(const std::string& modID) {
    return EmoteRegistryManager::GetSingleton()->GetAllRegistriesForMod(modID);
}

geode::EmojiRegistry CustomEmotes::GetUneditedEmojiRegistryCopy() {
    auto copy = EmoteRegistryManager::GetSingleton()->GetUnmodifiedVanillaRegistry().clone();
    return copy;
}