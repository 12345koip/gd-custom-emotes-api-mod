#pragma once
#include <Geode/Geode.hpp>
#include <Geode/loader/EventExport.hpp>
#include <Geode/ui/Label.hpp>
#include "CustomEmotes.hpp"

#undef MY_MOD_ID
#define MY_MOD_ID "kx_.custom-emotes-api"

namespace CustomEmotes {
    class CustomEmojiRegistry: public geode::EmojiRegistry {
        private:
            /**
             * This CustomEmojiRegistry's name.
             */
            std::string m_name;

        protected:
            CustomEmojiRegistry(std::string name, const geode::EmojiRegistry& source):
                geode::EmojiRegistry(source.clone()), m_name(std::move(name)) {};

        public:
            /**
             * @brief Registers all custom emotes in the given CustomEmoteContainer to this CustomEmojiRegistry.
             * @param container The container of all emotes to be registered.
             * @note The CustomEmojiRegistry does not track further changes to the container. Those will need to be applied manually.
             * @note This function will skip over emojis with the same name as one that already exists in this registry.
             */
            GEODE_EVENT_EXPORT_MEMBER(CustomEmojiRegistry, void, RegisterContainer, (const CustomEmotesContainer* container), (this, container));

            /**
             * @brief Registers the given custom emote to this CustomEmojiRegistry.
             * @param emote The emote to register.
             * @return An error message if the emote could not be added.
             */
            GEODE_EVENT_EXPORT_MEMBER(CustomEmojiRegistry, geode::Result<>, RegisterEmote, (const CustomEmoteDef* emote), (this, emote));

            /**
             * @brief Returns this CustomEmojiRegistry's name.
             * @return The name of this CustomEmojiRegistry.
             */
            GEODE_EVENT_EXPORT_MEMBER_CONST(CustomEmojiRegistry, std::string, GetName, (), (this));

            /**
             * @brief Creates a new CustomEmojiRegistry from the given CustomEmotesContainer, registering all its emotes.
             * @param container The container to construct the registry from.
             * @return The container, if created successfully - otherwise, an error message.
             * @note The CustomEmojiRegistry does not track further changes to the container. Those will need to be applied manually.
             * @note This function will skip over emojis with the same name as one that already exists in this registry.
             */
            GEODE_EVENT_EXPORT_MEMBER_STATIC(geode::Result<CustomEmojiRegistry*>, FromContainer, (const CustomEmotesContainer* container, const geode::Mod* mod = geode::Mod::get()), (container, mod));

            /**
             * @brief Creates a new CustomEmojiRegistry for this mod.
             * @param name The name of the registry.
             * @param mod The mod to associate the new registry with. **Do not change this.**
             * @return The container, if created successfully - otherwise, an error message.
             */
            GEODE_EVENT_EXPORT_MEMBER_STATIC(geode::Result<CustomEmojiRegistry*>, create, (std::string name, const geode::Mod* mod = geode::Mod::get()), (name, mod));
    };

    /**
     * @brief Returns the CustomEmojiRegistry given its name and mod ID.
     * @param modID The ID of the mod that created the target registry.
     * @param name The name of the target registry.
     * @return The target registry, if found - otherwise, an error message.
     */
    GEODE_EVENT_EXPORT(geode::Result<CustomEmojiRegistry*>, GetCustomEmojiRegistryByName, (const std::string& modID, const std::string& name), (modID, name));

    /**
     * @brief Returns a copy of the unedited vanilla geode::EmojiRegistry.
     * @return A copy of the emoji registry.
     */
    GEODE_EVENT_EXPORT(geode::EmojiRegistry, GetUneditedEmojiRegistryCopy, (), ());
}

#undef MY_MOD_ID