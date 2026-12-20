#define GEODE_DEFINE_EVENT_EXPORTS
#include "include/CustomEmojiRegistry.hpp"
#include "include/ExtendedCompatability.hpp"
#include "src/Impl/EmojiRegistryManager/EmojiRegistryManager.hpp"

using namespace CustomEmotes;
using namespace CustomEmotes::Impl;
using namespace geode::prelude;

std::string CustomEmojiRegistry::GetName() const {
    return this->m_name;
}

void CustomEmojiRegistry::RegisterContainer(const CustomEmotesContainer* container) {
    const auto* registryManager = EmoteRegistryManager::GetSingleton();

    for (const auto* def: container->GetAllCustomEmoteDefs()) {
        const auto& emoteName = def->GetEmoteDef()->m_name;
        const auto u32NameRes = registryManager->U32StringForEmoteName(emoteName);

        if (u32NameRes.isErr()) {
            log::warn(
                "could not register custom emote '{}' into custom emoji registry '{}': {}",
                emoteName, this->m_name, u32NameRes.unwrapErr()
            );
            continue;
        }

        this->insert(
            u32NameRes.unwrap(),
            fmt::format("particle_{}_001.png", def->GetAbsoluteParticleIndex())
        );
    }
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
        return Err("registry with name '{}' already exists for this mod");

    CustomEmojiRegistry registry (std::move(name), registryManager->GetUnmodifiedVanillaRegistry());
    auto* ptr = registryManager->StoreRegistryForMod(mod->getID(), std::move(registry));
    return Ok(ptr);
}







//non-members.

Result<CustomEmojiRegistry*> CustomEmotes::GetCustomEmojiRegistryByName(const std::string& modID, const std::string& name) {
    return EmoteRegistryManager::GetSingleton()->CustomEmojiRegistryByName(modID, name);
}

const std::vector<CustomEmojiRegistry*> ExtendedCompatability::GetAllCustomEmojiRegistriesForMod(const std::string& modID) {
    return EmoteRegistryManager::GetSingleton()->GetAllRegistriesForMod(modID);
}

geode::EmojiRegistry CustomEmotes::GetUneditedEmojiRegistryCopy() {
    auto copy = EmoteRegistryManager::GetSingleton()->GetUnmodifiedVanillaRegistry();
    return copy;
}