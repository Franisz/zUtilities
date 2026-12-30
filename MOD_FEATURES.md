# Mod-controlled feature locks

Declare only the flags you need as **global integers in the game scripts** (Gothic.dat).
The menu has its own parser and does not provide these globals. Every flag starts with
`ZUTILITIES_DISABLE_`. A nonzero value blocks the named zUtilities behavior. Zero returns
control to the player. A missing symbol, a different type, a class member or an array
with multiple elements has no effect. No external registration is required.

## Example for a custom HUD

```daedalus
// This HUD owns the player's HP, mana and breath bar rectangles.
const int ZUTILITIES_DISABLE_HealthBarPos = 1;
const int ZUTILITIES_DISABLE_ManaBarPos = 1;
const int ZUTILITIES_DISABLE_SwimBarPos = 1;

// The mod takes over target positioning only while its custom HUD is active.
var int ZUTILITIES_DISABLE_ShowEnemyBarAboveHim;

func void MyMod_SetCustomHUD(var int active)
{
    ZUTILITIES_DISABLE_ShowEnemyBarAboveHim = active;
};
```

Call `MyMod_SetCustomHUD(1);` and `MyMod_SetCustomHUD(0);` when changing HUDs.
If the mod always owns the target bar, use a constant set to 1 instead of the
variable and setter. When taking over an already positioned bar, set the flag
before laying out the HUD. Allow one game loop for zUtilities to release its
previous layout. It restores only geometry still matching its last write on the
same view. A replacement view or a position changed by the mod is left alone.

The engine continues to draw all four bars. The position locks cover zUtilities
size changes too, including the extra height for inside text. Value text, recovery
previews, protections and other icons remain independently configured by the player.

## Complete public list

| Daedalus symbol | Behavior blocked |
| --- | --- |
| `ZUTILITIES_DISABLE_HealthBarPos` | Custom HP bar position and size. |
| `ZUTILITIES_DISABLE_ManaBarPos` | Custom mana bar position and size. |
| `ZUTILITIES_DISABLE_SwimBarPos` | Custom breath bar position and size. |
| `ZUTILITIES_DISABLE_ShowEnemyBarAboveHim` | Moving or resizing the target bar and moving the NPC name. |
| `ZUTILITIES_DISABLE_CenterInvItems` | Centered inventory preview, camera shift and associated rotation changes. |
| `ZUTILITIES_DISABLE_LabelItems` | Inventory category labels, including any mission and unread coloring on those labels. |
| `ZUTILITIES_DISABLE_UnreadDocuments` | Pink highlight on unread documents only. Category labels can still appear. |
| `ZUTILITIES_DISABLE_UnreadBookstands` | Green highlight on unread bookstands (`ColorInter`). |
| `ZUTILITIES_DISABLE_ActivateUsedMunition` | Marking used ammunition as active in the inventory. |
| `ZUTILITIES_DISABLE_LogBookColoring` | New and unread journal topic colors. Read history continues to update. |
| `ZUTILITIES_DISABLE_LogBookSortTopics` | Moving topics to the front on future entries. Existing order is preserved. |
| `ZUTILITIES_DISABLE_FocusColors` | Name coloring for NPCs, items and locks (`ColorNpcs`, `ColorItems`, `ColorLockables`). |
| `ZUTILITIES_DISABLE_AlternativeDialogueBoxes` | Full-width dialogue boxes and centered choices. |
| `ZUTILITIES_DISABLE_RememberLockCombination` | Restoring remembered lockpicking progress after a failed attempt. |
| `ZUTILITIES_DISABLE_RemoveEmptyBodies` | Additional corpse removal. Pending fades are cancelled. |
| `ZUTILITIES_DISABLE_TrampleMeatbugs` | Killing meatbugs by stepping on them. |

The plugin has no general newly acquired item marker. Its pink document marker
uses the item's state function. Items with other uses can have a pink category
color independently of whether a document was read. Journal markers are separate.

## Timing and menu

zUtilities reads the game parser after DAT initialization and rebinds the names
after starting a game, loading a save or changing levels. A value change takes
effect at the next game or menu loop, including pause and resume. Set variable
flags from your mod's initialization and load logic when their values depend on
world or quest state. Use constants for conflicts that must always be blocked.
A lock cannot undo a completed action such as a removed corpse.

### Existing cutscene handling

Time acceleration keeps its existing behavior. The game script flags
`ISINCAMERA` and `ISINFINALBOARDS` already count as cutscenes in
`PlayerHelper::IsInCutscene()`. During a cutscene, zUtilities suspends its own
active multiplier and skips the speed hotkey. It can resume the previous speed
when the cutscene ends, provided another system has not taken over the timer.
These are existing cutscene signals, separate from the 16 feature locks.

### Menu

The zUtilities menu shows **[X] Blocked by mod** (Polish **Zablokowane przez mod**).
A marked row keeps its configured value and rejects changes while locked.
Position and document flags without a menu row are listed in the relevant page
heading. Locks never write to Gothic.ini or to the plugin's save data.

The list deliberately excludes extra HUD indicators, protection icons, damage
popups, clocks, save reminders, quick saves, vegetation, debug
commands and individual styling, sizing or key settings.

## Offline check

From an x86 Visual Studio developer prompt at the repository root, run

```bat
if not exist out mkdir out
cl /nologo /EHsc /std:c++17 /W4 /WX /Foout/ /Feout/FeatureLocks.exe tests/FeatureLocks.cpp
out\FeatureLocks.exe
```

This runs the resolver, menu and bar layout code with test doubles and checks the
catalogue against this document and the shipped menu script. It does not start Gothic.
