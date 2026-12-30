// This file added in headers queue
// File: "Sources.h"
#include "resource.h"

namespace GOTHIC_ENGINE {
  HOOK Hook_oCSpawnManager_DeleteNpc PATCH( &oCSpawnManager::DeleteNpc, &oCSpawnManager::DeleteNpc_Union );
  void oCSpawnManager::DeleteNpc_Union( oCNpc* npc ) {
    if ( npc ) {
      // Logical deletion can bypass world removal for an already disabled NPC.
      npc->AddRef();
    }
    THISCALL( Hook_oCSpawnManager_DeleteNpc )( npc );
    if ( npc ) {
      ForgetFadingBody( npc );
      npc->Release();
    }
  }

  HOOK Hook_zCWorld_VobRemovedFromWorld PATCH( &zCWorld::VobRemovedFromWorld, &zCWorld::VobRemovedFromWorld_Union );
  void zCWorld::VobRemovedFromWorld_Union( zCVob* vob ) {
    // Forgetting cached state can release the plugin's last retained reference.
    // Keep the vob alive until the engine's removal callback has finished too.
    if ( vob )
      vob->AddRef();
    if ( vob ) {
      if ( oCNpc* npc = vob->CastTo<oCNpc>() ) {
        ForgetFadingBody( npc );
      }
      noGrass.ForgetVob( vob );
    }
    THISCALL( Hook_zCWorld_VobRemovedFromWorld )( vob );
    if ( vob )
      vob->Release();
  }

  static void RefreshFeatureLocks() {
    const auto previous = FeatureLocks::current;
    FeatureLocks::Refresh();
    const auto changes = previous ^ FeatureLocks::current;
    if ( changes.none() )
      return;

    const auto changed = [&]( Feature id ) { return changes.test( static_cast<size_t>( id ) ); };
    if ( changed( Feature::RemoveEmptyBodies ) )
      ClearFadingBodies();
    if ( changed( Feature::RememberLockCombination ) )
      KnownLockCombination = 0;
    if ( changed( Feature::CenterInvItems ) )
      ResetItemRender();
  }

  void Game_Entry() {
  }

  void Game_Init() {
    FeatureLocks::Resume();
    Options::ReadOptions();
    noGrass.Update();
    Options::AddTrivias();
    RegisterCommands();
    quickSave = new QuickSave();
  }

  void Game_Exit() {
    FeatureLocks::Suspend();
    playerStatus.ReleaseBars();
    for ( ; popups.GetNum() > 0; )
      delete popups[0];
    DamageTypes::styles.clear();
    ClearFadingBodies();
    noGrass.RestoreVisibility();
  }

  void Game_PreLoop() {
  }

  void Game_Loop() {
    RefreshFeatureLocks();
    for ( int i = (int)popups.GetNum() - 1; i >= 0; i-- )
      popups[i]->Update();

    quickSave->Loop();
    playerStatus.Loop();
  }

  void Game_PostLoop() {
  }

  void Game_MenuLoop() {
    RefreshFeatureLocks();
    quickSave->MenuLoop();
  }

  // Information about current saving or loading world
  TSaveLoadGameInfo& SaveLoadGameInfo = UnionCore::SaveLoadGameInfo;

  void Game_SaveBegin() {
    quickSave->isSaving = true;
    // Fade tracking is session-only; save the NPC's original render/state values.
    ClearFadingBodies();
    playerStatus.Clear();
  }

  void Game_SaveEnd() {
    quickSave->saveEnd = true;
    Archive();
    playerStatus.ResetSaveReminder();
  }

  void LoadBegin() {
    FeatureLocks::Suspend();
    playerStatus.ReleaseBars();
    ResetItemRender();
    KnownLockCombination = 0;
    quickSave->isLoading = true;
#if ENGINE >= Engine_G2
    playerStatus.pickpocketInfos.EmptyList();
#endif
    playerStatus.Clear();
    playerStatus.ResetTimeMultiplier();
    for ( ; popups.GetNum() > 0; )
      delete popups[0];
    noGrass.RestoreVisibility();
    lastActiveMunition = nullptr;
    DamageMaskHelper::ClearRangedDamage();
    ClearFadingBodies();
#if ENGINE >= Engine_G2
    vfxs.clear();
#endif
    playerTrfCopy = nullptr;
  }

  void LoadEnd() {
    FeatureLocks::Resume();
    Unarchive();
#if ENGINE >= Engine_G2
    playerStatus.GetPickpocketInfos();
#endif
    playerStatus.ResetSaveReminder();
    noGrass.UpdateVisuals();
  }

  void Game_LoadBegin_NewGame() {
    LoadBegin();
  }

  void Game_LoadEnd_NewGame() {
    LoadEnd();
  }

  void Game_LoadBegin_SaveGame() {
    LoadBegin();
  }

  void Game_LoadEnd_SaveGame() {
    LoadEnd();
  }

  void Game_LoadBegin_ChangeLevel() {
    LoadBegin();
  }

  void Game_LoadEnd_ChangeLevel() {
    LoadEnd();
  }

  void Game_LoadBegin_Trigger() {
  }

  void Game_LoadEnd_Trigger() {
  }

  void Game_Pause() {
    RefreshFeatureLocks();
  }

  void Game_Unpause() {
    RefreshFeatureLocks();
    Options::ReadOptions();
  }

  void Game_DefineExternals() {
    DamageTypes::RegisterDefaults();
    parser->DefineExternal( "zUtilities_RegisterDamageType", DamageTypes::RegisterExternal, zPAR_TYPE_VOID,
      zPAR_TYPE_STRING, zPAR_TYPE_INT, zPAR_TYPE_INT, zPAR_TYPE_INT, zPAR_TYPE_INT, 0 );
  }

  void Game_ApplyOptions() {
    noGrass.Update();
  }

  /*
  Functions call order on Game initialization:
    - Game_Entry           * Gothic entry point
    - Game_DefineExternals * Define external script functions
    - Game_Init            * After DAT files init

  Functions call order on Change level:
    - Game_LoadBegin_Trigger     * Entry in trigger
    - Game_LoadEnd_Trigger       *
    - Game_Loop                  * Frame call window
    - Game_LoadBegin_ChangeLevel * Load begin
    - Game_SaveBegin             * Save previous level information
    - Game_SaveEnd               *
    - Game_LoadEnd_ChangeLevel   *

  Functions call order on Save game:
    - Game_Pause     * Open menu
    - Game_Unpause   * Click on save
    - Game_Loop      * Frame call window
    - Game_SaveBegin * Save begin
    - Game_SaveEnd   *

  Functions call order on Load game:
    - Game_Pause              * Open menu
    - Game_Unpause            * Click on load
    - Game_LoadBegin_SaveGame * Load begin
    - Game_LoadEnd_SaveGame   *
  */

#define AppDefault True
  CApplication* lpApplication = !CHECK_THIS_ENGINE ? Null : CApplication::CreateRefApplication(
    Enabled( AppDefault ) Game_Entry,
    Enabled( AppDefault ) Game_Init,
    Enabled( AppDefault ) Game_Exit,
    Enabled( AppDefault ) Game_PreLoop,
    Enabled( AppDefault ) Game_Loop,
    Enabled( AppDefault ) Game_PostLoop,
    Enabled( AppDefault ) Game_MenuLoop,
    Enabled( AppDefault ) Game_SaveBegin,
    Enabled( AppDefault ) Game_SaveEnd,
    Enabled( AppDefault ) Game_LoadBegin_NewGame,
    Enabled( AppDefault ) Game_LoadEnd_NewGame,
    Enabled( AppDefault ) Game_LoadBegin_SaveGame,
    Enabled( AppDefault ) Game_LoadEnd_SaveGame,
    Enabled( AppDefault ) Game_LoadBegin_ChangeLevel,
    Enabled( AppDefault ) Game_LoadEnd_ChangeLevel,
    Enabled( AppDefault ) Game_LoadBegin_Trigger,
    Enabled( AppDefault ) Game_LoadEnd_Trigger,
    Enabled( AppDefault ) Game_Pause,
    Enabled( AppDefault ) Game_Unpause,
    Enabled( AppDefault ) Game_DefineExternals,
    Enabled( AppDefault ) Game_ApplyOptions
  );
}
