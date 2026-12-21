#pragma once
#include <Geode/Geode.hpp>
#include "include/CustomEmotes.hpp"
#include "include/CustomEmojiRegistry.hpp"

namespace CustomEmotes::Impl {
    struct EmoteEntry {
        std::u32string registryKey;
        std::string frameName;
    };

    class EmoteRegistryManager final {
        private:
            std::unordered_map<const CustomEmoteDef*, EmoteEntry> m_registeredEmojis {};
            std::unordered_set<std::string> m_globalNames {};

            std::unordered_map<std::string, std::unordered_map<std::string, CustomEmojiRegistry>> m_modRegistries {};
            geode::EmojiRegistry m_unmodifiedVanillaRegistry;

            EmoteRegistryManager();

        public:

            geode::Result<> RegisterDefToAllLabels(const CustomEmoteDef* def);
            geode::Result<const EmoteEntry&> CreateOrGetEntryForDef(const CustomEmoteDef* def);

            const geode::EmojiRegistry& GetUnmodifiedVanillaRegistry() const {return this->m_unmodifiedVanillaRegistry;}
            CustomEmojiRegistry* StoreRegistryForMod(const std::string modID, CustomEmojiRegistry registry);
            bool RegistryWithNameExists(const std::string& modID, const std::string& containerName) const;
            geode::Result<CustomEmojiRegistry*> CustomEmojiRegistryByName(const std::string& modID, const std::string& containerName);
            const std::vector<CustomEmojiRegistry*> GetAllRegistriesForMod(const std::string& modID);

            static EmoteRegistryManager* GetSingleton() {
                static EmoteRegistryManager singleton;
                return &singleton;
            }
    };
}