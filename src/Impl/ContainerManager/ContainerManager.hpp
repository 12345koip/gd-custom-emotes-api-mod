#pragma once
#include <Geode/Geode.hpp>
#include "include/CustomEmotes.hpp"

namespace CustomEmotes::Impl {
    static constexpr int kStartingBase = 110000;
    static constexpr int kBaseStep = 150;

    class ContainerManager final {
        private:
            std::vector<std::unique_ptr<CustomEmotesContainer>> m_openContainers {};
            int m_currentEmoteBase = kStartingBase;

        public:
            const std::vector<std::unique_ptr<CustomEmotesContainer>>& GetEmoteContainers() const {return this->m_openContainers;}
            int GetNextEmoteContainerBase();
            void RegisterContainer(std::unique_ptr<CustomEmotesContainer>&& container);
            CustomEmoteDef* DefBySpriteTag(const int tag) const;
            CustomEmotesContainer* ContainerByName(const std::string_view name);

            static ContainerManager* GetSingleton() {
                static ContainerManager singleton;
                return &singleton;
            }
    };
}