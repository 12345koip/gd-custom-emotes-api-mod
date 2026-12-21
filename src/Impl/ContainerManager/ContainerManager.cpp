#include "ContainerManager.hpp"

using namespace CustomEmotes::Impl;
using namespace geode::prelude;

int ContainerManager::GetNextEmoteContainerBase() {
    const auto base = this->m_currentEmoteBase;
    this->m_currentEmoteBase += kBaseStep;
    return base;
}

void ContainerManager::RegisterContainer(std::unique_ptr<CustomEmotesContainer>&& container) {
    this->m_openContainers.push_back(std::move(container));
}

CustomEmotes::CustomEmoteDef* ContainerManager::DefBySpriteTag(const int tag) const {
    if (tag < kStartingBase) return nullptr;

    const int slot = (tag - kStartingBase) / kBaseStep;
    if (slot >= this->m_openContainers.size()) return nullptr;

    const auto result = this->m_openContainers[slot]->DefByAbsoluteIndex(tag);
    return result.unwrapOr(nullptr);
}

CustomEmotes::CustomEmotesContainer* ContainerManager::ContainerByName(const std::string_view name) {
    auto it = std::ranges::find(this->m_openContainers, name, &CustomEmotesContainer::GetName);
    if (it == this->m_openContainers.end()) return nullptr;

    return it->get();
}