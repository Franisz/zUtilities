# zUtilities

This is a plugin with a set of many quality-of-life and utility features made for [Union](https://worldofplayers.ru/threads/40376/) **1.0m** for Gothic 1 and 2 games. Plugin can also be found on [Steam Workshop](https://steamcommunity.com/sharedfiles/filedetails/?id=2792434617).

### Features

> Plugin options can be changed in `gothic.ini`.

> Some of the options can also be changed via ingame menu. (Requires Union 1.0m or higher.)

- Quickly save / load game with `F10` and `F12` keys.

  - Shortcuts can be changed with `KeyQuickSave` and `KeyQuickLoad` options. A full list of available keys to choose from is [there](https://github.com/Franisz/zUtilities/blob/master/zUtilities/KeyCode.h).
  - Range of save slots used for quick save can be adjusted in `gothic.ini` with `MinSaveSlot`, `MaxSaveSlot` options. Default, it's 6 bottom slots.
  - Print information about the save name and slot number after a quick save/load action is performed by setting the `PrintQuickSaveLoadInfo` option to `1`.
  - Notice strings are set automatically depending on system language but still can be changed manually in `gothic.ini` with `CantSave`, `CantLoad`, `NoSave`, `SaveCompleted` and `LoadCompleted` options.
  - This feature can be disabled in `gothic.ini` with `QuickSaveMode` option.
  - Change `QuickSaveMode` option for different style or disable: `0` - _Disabled_, `1` - _Standard_, `2` - _Alternative_.
  - Game can also be quick loaded from main menu by pressing `KeyQuickLoad`.
  - Save can be automatically loaded after game start when `QuickLoadAfterGameStart` is set to `1`.

- Changes name color of focused npcs, containers, doors and items.

  - Npcs: `Red` - hostile / wants to kill you, `Orange` - angry / pissed off, `Cyan` - partymember, `Green` - friendly, `Slightly green` - friendly guild, `White` - neutral / dead, `Grey` - dead and looted.
  - Lockables: `Red` - requires a key you do not have, `Magenta` - requires a key you have, `Orange` - requires lockpicking, `Light red` - can be opened with a key or lockpick and you do not have the key, `Pink` - can be opened with a key or lockpick and you have the key, `Green` - open with items, `Very Dark Grey` - permanently closed or opened and empty.
  - Items: `White` - default / item can be taken, `Slightly orange` - someone will catch the hero stealing.
  - Intractable book stands: `Green` - unread, `White` - default / read.
  - Each group can be disabled separately in `gothic.ini` with `ColorNpcs`, `ColorLockables`, `ColorItems` and `ColorInter` options.

- Renders the selected inventory item in the center of the screen instead of in the item description box.

  - Camera in inventory will be shifted a bit, so the item doesn't cover the hero.
  - In Gothic 2 item will be animated only if item has `inv_animate` property set to true.
  - In Gothic 1 item will be displayed on the left or right when trading.
  - This feature can be disabled in `gothic.ini` with `CenterInvItems` option.

- Renders labels for items in the inventory based on item parameters.

  - All icons are made via [Game-icons.net](https://game-icons.net/) website.
  - There are many possible icons to appear when item has right parameters. There are labels even for items that don't exist in original game like shields, helmets, armors requiring attribute and more.
  - Label can be set to render behind item model, so it doesn't cover it. Set `PutLabelBehind` option to `1` in order to do that.
  - `LabelMissionItems` option allows items with `ITEM_MISSION` flag to have special mission flag. This option is disabled by default.
  - Label scale can be adjusted in `gothic.ini` with `LabelScale` option.
  - This feature can be disabled in `gothic.ini` with `LabelItems` option.

- Displays a popup when dealing damage.

  - This feature is inspired by [New World](https://www.newworld.com/)'s damage label and based on [AlterDamage](https://github.com/UnresolvedExternal/Union_AlterDamage) popup code.
  - Set `DamagePopupMode` option to `1` for _Alter Damage_ style, `2` for _New World_ style and `0` to disable this feature completely.
  - Popup scale depends on the amount of damage dealt compared to the target's max hp, the fact if the hit was critical or not and `Scale` option from `SystemPack.ini`. Base scale can also be adjusted in `gothic.ini` with `DamagePopupScale`.
  - Icons and base colors are unique for every damage type and each can be separately disabled in `gothic.ini` with `DamagePopupShowIcons` and, `DamagePopupColorDmgTypes` options.
  - By default the number has the same color as the icon, but it can be disabled in `gothic.ini` with `DamagePopupColorOnlyIcon` option.
  - Mods can [register custom damage icons and colors](#custom-damage-popups-for-modders) from Daedalus.

- Adds few features for status bars.

  - Focused npc hp bar is displayed right above his name. This can be disabled with `ShowEnemyBarAboveHim` option.
  - Added option to show numeric values of status bars. Change `StatusBarValueMode` option for different style or disable: `0` - _Disabled_, `1` - _Above_, `2` - _PointToCenter_, `3` - _Inside_. By default, option to show value above bar is active.
  - Optionally, text labels can be set to be displayed right next to the bar value. Set `StatusBarNames` like so: `Health|Mana|Stamina`. Leave empty and no text will appear.
  - Health, mana and swim status bars position can be changed with `HealthBarPos`, `ManaBarPos` and `SwimBarPos` options.
    - Four positions need to be defined in a form `x1|y1|x2|y2` that reflects a virtual position in `0|0|8192|8192` scope.
    - Default health bar position for systempack `Scale=1` is: `43|7873|1122|8085` and for `Scale=0`: `43|7964|811|8116`
    - Default mana bar position for systempack `Scale=1` is: `7053|7873|8132|8085` and for `Scale=0`: `7381|7964|8149|8116`
    - Default swim bar position for systempack `Scale=1` is: `3556|7873|4635|8085` and for `Scale=0`: `3712|7964|4480|8116`
    - Leave options empty to use default positions.

- Allows to change world speed multiplier.

  - This feature is completely disabled by default and can be enabled with `UseTimeMultiplier` option.
  - Time multipliers can be changed with `TimeMultipliers` option like so: `0.65|1.0|2.7|3.5`.
  - Invalid, nonfinite and nonpositive multipliers are ignored. If no valid values remain, normal speed (`1.0`) is used.
  - World speed will cycle in the order of set multipliers after pressing `Z`. Shortcut can also be changed with `KeyTimeMultiplier` option.
  - Currently used multiplier will be shown next to the time icon.

- Displays protection icons and values next to the focused NPC's health bar.

  - `ShowTargetProtectionInFight` applies when a weapon or spell is drawn. `ShowTargetProtectionNoFight` applies otherwise. Transformation into a monster uses fight mode.
  - Both options accept these modes:
    - `0` - _Disabled_: hide protection icons and values.
    - `1` - _CurrentWeapon_: show protections for the drawn weapon or spell. Outside combat, include equipped melee and ranged weapons and spells, so several icons can appear.
    - `2` - _All_: show all seven standard protection types, subject to the filters below.
  - An immortal target shows one cracked shield. Immunity to an individual damage type is displayed as `IMM` and counts as a nonzero protection value.
  - `TargetProtectionIconStyle`: `0` - _DamagePopup_ uses damage type icons and colors; `1` - _Shields_ uses colored shields.
  - `TargetProtectionIconPosition`: `0` - _Top_ places a row above a floating health bar, or below the fixed health bar when `ShowEnemyBarAboveHim=0`. `1` - _Right_ places a column beside the bar. A single icon is placed beside the bar in either mode. The layout reserves room for the NPC name and reward icons, wraps wide rows, and switches a column to rows when it cannot fit.
  - These filters apply only to _All_ mode:
    - `HideTargetProtectionZeroValues` hides zero protection values, while keeping immunity visible.
    - `HideTargetProtectionFallDamage`, `HideTargetProtectionFlyDamage`, and `HideTargetProtectionFireDamage` hide the respective types, including immunity. A type is hidden if any applicable filter hides it.
  - Ranged protections first use the matching ammunition's damage types, then the ranged weapon's types if ammunition metadata is unavailable. If neither supplies a damage type, `DistanceWeaponDamageType` supplies a fallback bitmask: add `Barrier=1`, `Blunt=2`, `Edge=4`, `Fire=8`, `Fly=16`, `Magic=32`, `Point=64`, or `Fall=128`. For example, `72` means Fire + Point; `0` uses Point by default.
  - Actual ranged hits update the damage type for the current weapon and ammunition and take precedence over item metadata. This learned value survives menu changes and resets when ranged equipment changes or a world is loaded; it does not change the configured fallback.
  - On upgrade, the old `ShowTargetProtection`, `ShowProtOnlyInFight`, and `ShowProtAllDamageTypes` settings initialize missing mode and zero-filter options. Explicit new settings take precedence. Invalid mode, style, and position values reset to their defaults.

- Displays coin icon next to the focused npc name if player can pickpocket him.

  - This feature can be disabled in `gothic.ini` with `ShowPickpocketIcon` option.
  - Works in G2/G2A only.

- Displays punch icon next to the focused npc name if player can defeat (beat) this npc to gain experience.

  - This feature can be enabled in `gothic.ini` with `ShowHumanNpcXpRewardIcon` option.

- Changes color of log entry titles in player's log book.

  - New log entries will appear green and updated ones will be orange.
  - This feature can be disabled in `gothic.ini` with `LogBookColoring` option.

- Moves logbook topics to the top of their list whenever a new entry is added.

  - Enabled by default. Toggle `LogBookSortTopics` in the _Miscellaneous 2_ menu or `gothic.ini`.
  - Turning it off stops future reordering and keeps the current topic order.

- Allows to change color of selected text line in dialogues with `SelectedDialogueColor` option.

  - Enter any color in `R|G|B` or `R|G|B|A` format, e.g.: `30|200|60|255`
  - Leave option empty to keep using default color.

- Allows to use alternative way of opening locks with lockpicks.

  - Essentially, the combination doesn't reset after fail. The player can keep going forward without the need to reenter the already discovered combination over again after every fail.
  - This is disabled by default and can be enabled with `RememberLockCombination` option.

- Allows to display current system time in 24H format.

  - This is disabled by default and can be enabled in two ways. Set `ShowSystemTime` option to `1` for `Hour:Minute` format, `2` for `Hour:Minute:Second` format.

- Allows to display current in game time.

  - This is disabled by default and can be enabled with `ShowGameTime` option.

- Allows to display currently used munition amount.

  - This is disabled by default and can be enabled with `ShowMunitionAmount` option.

- Reminds the player to save the game by displaying an icon with a timer after playing without saving the game for too long.

  - By default, it reminds the player after 5 minutes since the last save game. Timer can be changed in `gothic.ini` with `SaveReminder` option. Feature can be turned off completely by setting `SaveReminder` to `-1`.

- Allows killing meatbugs by stepping on them.

  - This feature can be disabled in `gothic.ini` with `TrampleMeatbugs` option.

- Highlights munition used by currently equipped ranged weapon.

  - This feature can be disabled in `gothic.ini` with `ActivateUsedMunition` option.

- Displays on the status bars how much hovered item will heal.

  - Heal value is based on the `count` value of the item associated with the `text` that is equal to the original recovery string variables `NAME_BONUS_HP` and `NAME_BONUS_MANA`.
  - This feature can be disabled in `gothic.ini` with `RecoveryVisualization` option.

- Allows to use alternative dialogue boxes when talking.

  - This is disabled by default and can be enabled with `AlternativeDialogueBoxes` option.

- Removes dead npcs with empty inventories from the world.

  - Npcs carrying mission items are never removed.
  - Change `RemoveEmptyBodies` for different removal modes: `0` - _Disabled_, `1` - _Fade away_, `2` - _Immediately_.
  - This feature is disabled by default.
  - Fading is cancelled and the original transparency, collision and sleeping state restored if the corpse gains inventory or mission items, or removal is disabled.
  - Reviving an NPC cancels its fade while preserving the resurrection's collision, sleeping and visibility changes. Any remaining fade transparency is removed.

- Hides grass and other configured world object visuals.

  - This is disabled by default and can be enabled with `NoGrass` option.
  - Visuals to hide are configured as comma-separated, case-insensitive wildcard patterns in `NoGrassVisualNames0`, `NoGrassVisualNames1`, `NoGrassVisualNames2` and any additional sequential `NoGrassVisualNamesX` entries.
  - The plugin creates the first three visual-name lists with defaults for common grass, plants, bushes, mushrooms and water vegetation.
  - Vobs with dynamic collision are left visible by default. Set `NoGrassRemoveVobsWithDynamicCollisions` to `1` to hide their visuals too.
  - In debug mode, use `zutilities showvobsvisualnames` to display nearby visual names. Hidden visuals are orange; set `NoGrassDebugShowHidden` to `0` to omit them.

- Display debug info data about focused vob or selected in the inventory item.

  - Use `zutilities debug` command to toggle on/off.
  - While debug command is active, `zutilities showtriggers` command can be toggled to display invisible triggers.
  - While debug command is active, `zutilities showvobsvisualnames` command can be toggled to display nearby vob visual names.

- Insert all items into inventory with `zutilities giveallitems` command.

- Check currently used plugin version through in game console with `zutilities version` command.

### Mod-controlled feature locks

Mod authors can use global Daedalus integers to disable conflicting zUtilities behaviors at runtime. See the [complete list of flags and custom HUD example](MOD_FEATURES.md).

### Custom damage popups for modders

The Daedalus external `zUtilities_RegisterDamageType(var string icon, var int damageType, var int r, var int g, var int b)` returns `void`. Call it from your existing `INIT_GLOBAL`, for example with a poison texture supplied by your mod.

```daedalus
const int DAM_POISON = 256;

func void INIT_GLOBAL()
{
    zUtilities_RegisterDamageType("MYMOD_POISON", DAM_POISON, 100, 220, 60);
};
```

- Pass the texture name directly. For `MYMOD_POISON-C.TEX`, use `"MYMOD_POISON"`. zUtilities adds no prefix.
- Use one positive bit flag beyond Gothic's eight built-in flags, such as `256`, `512` or `1024`. Empty names, built-in flags and combined masks are ignored during registration. RGB channels are clamped to 0–255. Registering the same flag again updates future popups.
- Your mod must include the flag in the hit's `oSDamageDescriptor.enuModeDamage`. A registered flag takes priority over built-in types, so `DAM_FIRE | DAM_POISON` shows poison. If several registered flags match, the lowest one wins. Otherwise the usual damage selection applies.
- The popup settings and special colors for critical hits, party members, zero damage and healing still apply. Registration only controls the popup. It adds no damage calculation or NPC protection slot, and changing HP directly without an `OnDamage` event creates no popup.

### Options

<details>
  <summary>Automatically generated plugin section with default settings.</summary>

```ini
[ZUTILITIES]
TrampleMeatbugs=1
; ... enables (1) or disables (0) a way of killing meatbugs by stepping on them

CenterInvItems=1
; ... enables (1) or disables (0) inventory item rendering in the center of the screen instead of the item description box

RememberLockCombination=0
; ... enables (1) or disables (0) alternative way of opening locks, where discovered combination doesn't reset after fail

ActivateUsedMunition=1
; ... enables (1) or disables (0) highlighting currently used ranged weapon munition in the inventory

AlternativeDialogueBoxes=0
; ... enables (1) or disables (0) alternative dialogue boxes style

SelectedDialogueColor=
; ... defines color of selected line in dialogues
; ... use 'R|G|B' or 'R|G|B|A' format
; ... leave empty to use default color

LogBookColoring=1
; ... enables (1) or disables (0) coloring of new and unread topics in logbook

LogBookSortTopics=1
; ... enables (1) or disables (0) moving logbook topics to the top when a new entry is added

ShowSystemTime=0
; ... on screen display of system time (24H format), (0) - 'Disabled', (1) - 'Hour:Minute format', (2) - 'Hour:Minute:Second format

ShowGameTime=0
; ... enables (1) or disables (0) on screen display of in game time

ShowMunitionAmount=0
; ... enables (1) or disables (0) on screen display of currently used munition amount

ShowPickpocketIcon=1
; ... enables (1) or disables (0) coin icon next to the focused npc name when it can be pickpocketed

ShowHumanNpcXpRewardIcon=0
; ... enables (1) or disables (0) punch icon next to the focused npc name when it can be defeated to gain experience

UseTimeMultiplier=0
; ... enables (1) or disables (0) time speed multiplier

KeyTimeMultiplier=KEY_Z
; ... key for cycling time speed

TimeMultipliers=1.0|2.5
; ... defines time multipliers

SaveReminder=5
; ... Time in minutes after which the reminder to save the game appears on the screen
; ... set to -1 to disable

ShowTargetProtectionNoFight=0
;... specifies mode for showing target protection in no fight mode by
;... (0) - 'Disabled', (1) - 'CurrentWeapon', (2) - 'All'

ShowTargetProtectionInFight=1
;... specifies mode for showing target protection in fight mode by
;... (0) - 'Disabled', (1) - 'CurrentWeapon', (2) - 'All'

TargetProtectionIconStyle=0
;... specifies style for protection icons
;... (0) - 'DamagePopup', (1) - 'Shields'

TargetProtectionIconPosition=0
;... specifies position for protection icons
;... (0) - 'Top', (1) - 'Right'

DistanceWeaponDamageType=0
; ... fallback damage type bitmask when ranged weapon and ammunition damage types are unavailable
; ... add flags: Barrier=1, Blunt=2, Edge=4, Fire=8, Fly=16, Magic=32, Point=64, Fall=128
; ... 0 defaults to Point; 72 means Fire + Point
; ... actual hits can override the fallback for the current weapon and ammunition without changing this setting

HideTargetProtectionZeroValues=0
; ... hides protection icons with zero value; (0) - 'Disabled', (1) - 'Enabled'

HideTargetProtectionFallDamage=0
; ... hides protection icon for fall damage; (0) - 'Disabled', (1) - 'Enabled'

HideTargetProtectionFlyDamage=0
; ... hides protection icon for fly damage; (0) - 'Disabled', (1) - 'Enabled'

HideTargetProtectionFireDamage=0
; ... hides protection icon for fire damage; (0) - 'Disabled', (1) - 'Enabled'

RecoveryVisualization=1
; ... enables (1) or disables (0) visualization of healing that hovered in the inventory item gives

StatusBarValueMode=1
; ... specifies mode of showing status bar value, (0) - 'Disabled', (1) - 'Above', (2) - 'PointToCenter', (3) - 'Inside'

ShowEnemyBarAboveHim=1
; ... enables (1) or disables (0) showing enemy hp bar above his head

StatusBarNames=
; ... defines text label for status bars like so: 'Health|Mana|Stamina', leave empty if text is unwanted

HealthBarPos=
; ... defines position of health bar like so: 'x1|y1|x2|y2'
; ... default position for scale 1 is: '43|7873|1122|8085' and for scale 0: '43|7964|811|8116'
; ... leave empty to use default position

ManaBarPos=
; ... defines position of mana bar like so: 'x1|y1|x2|y2'
; ... default position for scale 1 is: '7053|7873|8132|8085' and for scale 0: '7381|7964|8149|8116'
; ... leave empty to use default position

SwimBarPos=
; ... defines position of swim bar like so: 'x1|y1|x2|y2'
; ... default position for scale 1 is: '3556|7873|4635|8085' and for scale 0: '3712|7964|4480|8116'
; ... leave empty to use default position

QuickSaveMode=1
; ... specifies QuickSave mode, (0) - 'Disabled', (1) - 'Standard', (2) - 'Alternative'
; ... QuickSave with [F10] and QuickLoad with [F12]

QuickLoadAfterGameStart=0
; ... enables (1) or disables (0) load last quicksave immediately after game starts

PrintQuickSaveLoadInfo=0
; ... enables (1) or disables (0) printing information which save and slot number has been quick saved/loaded

KeyQuickSave=KEY_F10
; ... key for QuickSave

KeyQuickLoad=KEY_F12
; ... key for QuickLoad

MinSaveSlot=15
; ... defines min range of used save slots

MaxSaveSlot=20
; ... defines max range of used save slots

CantSave=The game cannot be saved now!
; ... text appearing when game cannot be saved

CantLoad=The game cannot be loaded now!
; ... text appearing when game cannot be loaded

NoSave=Such a save does not exist!
; ... text appearing when something went wrong and incorrect save slot tried to be loaded

SaveCompleted=Game saved.
;... text appearing when game was quick saved

LoadCompleted=Game loaded.
;... text appearing when game was quick loaded

SaveName=QuickSave
; ... name used for quicksaves

ColorNpcs=1
; ... enables (1) or disables (0) coloring of focused npcs

ColorLockables=1
; ... enables (1) or disables (0) coloring of focused chests, doors and other lockables

ColorItems=1
; ... enables (1) or disables (0) coloring of focused items

ColorInter=1
; ... enables (1) or disables (0) coloring of interactive bookstands

LabelItems=1
; ... enables (1) or disables (0) inventory item labeling

LabelScale=1.25
; ... defines scale of the label

LabelMissionItems=0
; ... enables (1) or disables (0) labeling of item missions, this will overwrite previous label on any item with ITEM_MISSION flag

PutLabelBehind=0
; ... specifies if the label should be rendered behind the item

DamagePopupMode=1
; ... specifies DamagePopup mode, (0) - 'Disabled', (1) - 'Alter Damage', (2) - 'New World'

DamagePopupScale=1.10000002
; ... defines base scale of the popup

DamagePopupShowIcons=1
; ... enables (1) or disables (0) icons for the popup

DamagePopupColorDmgTypes=1
; ... enables (1) or disables (0) popup coloring by the damage type

DamagePopupColorOnlyIcon=0
; ... enables (1) or disables (0) coloring only the popup icon

RemoveEmptyBodies=0
; ... removing of dead empty bodies from the world
; ... 0 - turned off
; ... 1 - bodies fade away over time
; ... 2 - bodies are removed immediately

NoGrass=0
; ... enables (1) or disables (0) hiding visuals for grass and other specified vobs

NoGrassDebugShowHidden=1
; ... enables (1) or disables (0) showing names of hidden vobs in debug mode

NoGrassRemoveVobsWithDynamicCollisions=0
; ... enables (1) or disables (0) hiding visuals for vobs with dynamic collisions

NoGrassVisualNames0=*grass*, *farn*, *bush*, *smallweed*, nw_nature_plant*, nw_nature_sideplant*, *cavewebs*, *mushroom*
NoGrassVisualNames1=kb_grass*, kb_unter*, kb_green*, kb_pflan*, kb_farn*, kb_strauch*, ody_farn*
NoGrassVisualNames2=*duckweed*, *waterlili*
; ... comma-separated, case-insensitive wildcard patterns for visual names that should be hidden
; ... add more lists as sequential NoGrassVisualNamesX entries
```

</details>
