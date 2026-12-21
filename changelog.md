## v2.0.1
- New class: `CustomEmojiRegistry`. This, and the code working with it, provides an easy way for mods to specify what custom emotes they want to render in their `geode::Label`s. See the headers for more information.
- `CustomEmoteDef` now has a direct `GetName` method.
- The typo `Compatability` has been fixed across all namespaces and headers to `Compatibility`.
- The `CustomEmoteDef` and `CustomEmotesContainer` disabling/enabling system has been completely removed, due to it only half working in the first place, and there being no easy fix to make it consistently work.
- Fixed emote aliases not rendering in `geode::Label`s

## v1.1.0
- Added support for custom emotes in `geode::Label`s. This includes support for Mod Comments.

## v1.0.5
- Refactored a lot of things internally for performance

## v1.0.4
- Fixed an issue with laying out custom emotes where the header would sometimes be misplaced

## v1.0.3
- Fixed an issue with custom emotes breaking vanilla recent emotes

## v1.0.2
- New function for `CustomEmoteDef`: `GetOwningContainer`, to retrieve a `CustomEmoteDef`'s owning container
- Fixed a bug with stale state for enabling/disabling emotes
- Minor internal refactoring

## v1.0.1
- Compatibility with Better Emote Picker