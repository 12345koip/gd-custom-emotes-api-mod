### _**Note: This mod is intended for mod developers. If you have this mod installed, another mod is probably using it.**_

### Custom Emotes API
Custom Emotes API is an API mod providing a central support framework for adding custom emotes to RobTop's in-game system.

### Using this mod
First, specify it as a dependency in your `mod.json`:
```json
{
  "dependencies": {
    "kx_.custom-emotes-api": ">=2.0.0"
  }
}
```

Then, include the provided header:
```cpp
#include <kx_.custom-emotes-api/CustomEmotes.hpp>
```

This will provide you with three classes you can use to create and customize your own emotes:

- `CustomEmotesContainer`, which is used to group custom emotes of the same type together. One mod can create many custom emote containers, and each container will show as a separate section under an `EmotePickerPopup`.
- `CustomEmoteDef`, which represents a custom emote.
- `CustomEmoteOptions`, which are used to specify extra options when creating a `CustomEmoteDef`, such as scale or positional offset.

To create custom emotes, first create a `CustomEmotesContainer`, and then add your own emotes to it.

### Example code
Here is an example file used to create a custom emote using `image1.png`.
```cpp
#include <Geode/Geode.hpp>
#include <kx_.custom-emotes-api/CustomEmotes.hpp>

using namespace geode::prelude;
using namespace CustomEmotes;

$on_game(Loaded) {
    auto containerResult = CustomEmotesContainer::create("my emotes");
    if (!containerResult.ok()) return; //the container couldn't be created
    
    CustomEmotesContainer* container = containerResult.unwrap();
    
    //creating the emote with some extra options
    CustomEmoteOptions options {};
    options.color = ccColor3B {150, 150, 150};
    options.scale = 1.0f;
    
    auto emoteResult = container->NewEmoteFromImage(
        "image1.png"_spr, //file to use
        "my_emote", //name of emote (typing :name: will resolve this emote)
        options //extra options we specified earlier
    );

    if (emoteResult.ok()) { //created successfully
        log::info("custom emote created successfully");
    } else { //something went wrong.
        log::warn("custom emote could not be created. Reason: {}", emoteResult.unwrapErr();
    }
}
```
### Compatibility
Some mods may require access to some extended compatibility features to correctly support custom emotes. For this, a second header is supplied - `ExtendedCompatibility.hpp`. See that header for documentation.

### Emoji Registries
So that custom emotes can render across all `geode::Label`s, it modifies the base emoji registry applied to every label that supports emojis. This same registry is the one returned by `geode::EmojiRegistry::vanillaEmojis()`. If you would like to restrict your labels to a set amount of emojis, you can create a blank `CustomEmojiRegistry`, and only register the containers and individual emotes you want to it.

`CustomEmojiRegistry` is a small class extending `geode::EmojiRegistry` which provides quick methods you can use to add custom emotes to it without writing the long code out yourself.

For example:
```cpp
#include <Geode/Geode.hpp>
#include <kx_.custom-emotes-api/CustomEmotes.hpp>
#include <kx_.custom-emotes-api/CustomEmojiRegistry.hpp>
#include <kx_.custom-emotes-api/ExtendedCompatibility.hpp>

using namespace geode::prelude;
using namespace CustomEmotes;

$on_game(Loaded) {
    auto containerRes = ExtendedCompatibility::GetCustomEmotesContainerByName("target container");
    if (containerRes.isErr()) {
        log::warn("could not find desired container!");
        return;
    }

    CustomEmotesContainer* container = containerRes.unwrap();
    
    //There are two ways to do this. We can create the registry
    //and add it manually, or we can use FromContainer, which does it for us.
    //Note that both methods do not track changes to a container,
    //and you'll need to update the registry accordingly.
    auto registryRes = CustomEmojiRegistry::FromContainer(container);
    if (registryRes.isErr()) {
        //...
        return;
    }    

    CustomEmojiRegistry* registry = registryRes.unwrap();
    //Now you use it like any other geode::EmojiRegistry.
    //For example, say you have a geode::Label called label...
    label->setEmojiRegistry(*registry);
}
```

For all functions of the CustomEmojiRegistry, see its header file.


### Notes

- If you are creating an emote from a sprite in a spritesheet, use `CustomEmotesContainer::NewEmoteFromSpritesheet`.
- Emote aliases can be created using `CustomEmoteDef::AddAlias` or `CustomEmotesContainer::AddAliasForEmote`.
- Each `CustomEmotesContainer` has a size limit of 150 emotes.
- `CustomEmotesContainer`s support both relative and absolute emote indices, relative being an emote index based from the container's base offset, and absolute being an emote index based from 0. Emote indices are managed internally to prevent collisions.
- When reading properties from a `CustomEmoteDef` that direct getter methods aren't available for, use `GetEmoteDef` and read them from there.
- Custom emotes will **not** be placed in the recents section of the picker popup. This is because the emote's owner can't be guaranteed between sessions, so there's no way to ensure it is resolved to the correct emote.
- View the header file for further documentation.

### Bug Reports and Feature Requests
If you find an issue with this mod, or would like to request for a feature to be added, please open up an Issue on the [GitHub repository](https://www.github.com/12345koip/gd-custom-emotes-api-mod)!