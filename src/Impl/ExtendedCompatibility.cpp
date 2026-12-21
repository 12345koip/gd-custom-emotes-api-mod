#define GEODE_DEFINE_EVENT_EXPORTS

#include "include/ExtendedCompatibility.hpp"
#include "src/Impl/ContainerManager/ContainerManager.hpp"

using namespace geode::prelude;
using namespace CustomEmotes;
using namespace CustomEmotes::Impl;

const std::vector<CustomEmotesContainer*> ExtendedCompatibility::GetAllCustomEmoteContainers() {
    const auto& containersList = ContainerManager::GetSingleton()->GetEmoteContainers();

    std::vector<CustomEmotesContainer*> out {};
    out.reserve(containersList.size());

    std::ranges::transform(containersList.begin(), containersList.end(), std::back_inserter(out), [](const auto& container) -> CustomEmotesContainer* {
       return container.get();
    });

    return out;
}

Result<CustomEmotesContainer*> ExtendedCompatibility::GetCustomEmotesContainerByName(const std::string_view name) {
    auto* ptr = ContainerManager::GetSingleton()->ContainerByName(name);

    if (ptr)
        return Ok(ptr);
    else
        return Err("no container with name '{}' found", name);
}

CustomEmoteDef* ExtendedCompatibility::GetCustomEmoteDefBySpriteTag(const int tag) {
    return ContainerManager::GetSingleton()->DefBySpriteTag(tag);
}

int ExtendedCompatibility::GetInitialContainerBaseIndex() {
    return kStartingBase;
}

int ExtendedCompatibility::GetContainerBaseStep() {
    return kBaseStep;
}