#pragma once
#include <Geode/Geode.hpp>
#include <Geode/loader/EventExport.hpp>
#include "CustomEmotes.hpp"
#include "CustomEmojiRegistry.hpp"

#undef MY_MOD_ID
#define MY_MOD_ID "kx_.custom-emotes-api"

namespace CustomEmotes::ExtendedCompatibility {
    /**
     * @return All `CustomEmoteContainer`s.
     */
    GEODE_EVENT_EXPORT(const std::vector<CustomEmotesContainer*>, GetAllCustomEmoteContainers, (), ());

    /**
     * @brief Retrieves a CustomEmoteDef by its corresponding sprite's tag, returning `nullptr` if not found.
     * @param tag The corresponding EmoteSprite's tag.
     * @return The `CustomEmoteDef` if found, `nullptr` otherwise.
     */
    GEODE_EVENT_EXPORT(CustomEmoteDef*, GetCustomEmoteDefBySpriteTag, (const int tag), (tag));

    /**
     * @brief Retrieves the initial base offset used to index CustomEmoteDefs.
     * @return The initial base offset used to index CustomEmoteDefs.
     */
    GEODE_EVENT_EXPORT(int, GetInitialContainerBaseIndex, (), ());

    /**
     * @brief Returns the step applied to the CustomEmotesContainer base index each time a new one is created.
     * @return The step factor applied to the base.
     */
    GEODE_EVENT_EXPORT(int, GetContainerBaseStep, (), ());

    /**
     * @brief Retrieves a CustomEmotesContainer by its name.
     * @param name The name of the container to retrieve.
     * @return The name of the container, if found - otherwise, an error message.
     */
    GEODE_EVENT_EXPORT(geode::Result<CustomEmotesContainer*>, GetCustomEmotesContainerByName, (const std::string_view name), (name));

    /**
    * Returns all CustomEmojiRegistrys created by a given mod.
    * @param modID The ID of the mod to retrieve all registries for.
    * @return All the registries created by the given mod.
    */
    GEODE_EVENT_EXPORT(const std::vector<CustomEmojiRegistry*>, GetAllCustomEmojiRegistriesForMod, (const std::string& modID), (modID));
}

#undef MY_MOD_ID