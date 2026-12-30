// Supported with union (c) 2020 Union team
// Union SOURCE file

namespace GOTHIC_ENGINE {
  HOOK Ivk_Print_Union PATCH( &zCView::Print, &zCView::Print_Union );
  void zCView::Print_Union( int x, int y, const zSTRING& text ) {
    if ( focusColor.CanPrintFocus( this, x, y, text ) )
      return;

    THISCALL( Ivk_Print_Union )( x, y, text );
  }

  int oCNpc::GetAivar( zSTRING aivar ) {
    auto sym = parser->GetSymbol( aivar );
    if ( !sym )
      return 0;

    return this->aiscriptvars[sym->single_intdata];
  }

  void FocusColor::InitData() {
    zCPar_Symbol* sym = nullptr;

    sym = parser->GetSymbol( "NPCTYPE_FRIEND" );
    TYPE_FRIEND = ( sym ) ? sym->single_intdata : Invalid;

    sym = parser->GetSymbol( "CRIME_MURDER" );
    CRIME_MURDER = ( sym ) ? sym->single_intdata : Invalid;
  }

  bool FocusColor::CanStealNow( oCItem* item ) {
    static const int ZS_Clear = parser->GetIndex( "ZS_ClearRoom" );

#if ENGINE >= Engine_G2
    static const int ZS_Observe = parser->GetIndex( "ZS_ObservePlayer" );
#else
    static const int ZS_Observe = parser->GetIndex( "ZS_ObservePerson" );
#endif

    if ( !ZS_Observe || !ZS_Clear )
      return false;

    static const zCPar_Symbol* sym1 = parser->GetSymbol( "PERC_DIST_INDOOR_HEIGHT" );
    static const int PERC_DIST_INDOOR_HEIGHT = ( sym1 ) ? sym1->single_intdata : 250;

    static const zCPar_Symbol* sym2 = parser->GetSymbol( "PERC_DIST_ACTIVE_MAX" );
    static const float PERC_DIST_ACTIVE_MAX = sym2 ? static_cast<float>( sym2->single_intdata ) : 2000.0f;

    oCPortalRoom* playerRoom = player->GetCurrentPortalRoom();

    zCArray<zCVob*> vobs;
    player->CreateVobList( vobs, PERC_DIST_ACTIVE_MAX );

    for ( int i = 0; i < vobs.GetNum(); i++ ) {
      oCNpc* npc = vobs[i]->CastTo<oCNpc>();
      if ( !npc || !npc->homeWorld )
        continue;

      if ( npc->attribute[NPC_ATR_HITPOINTS] <= 0 || npc == player )
        continue;

      if ( !npc->HasPerception( NPC_PERC_ASSESSTHEFT ) )
        continue;

      const float perceptionDistance = std::trunc( npc->GetDistanceToVob( *player ) );
      if ( !npc->IsInPerceptionRange( NPC_PERC_ASSESSTHEFT, perceptionDistance ) )
        continue;

#if ENGINE >= Engine_G2
      if ( playerRoom && playerRoom->GetOwnerGuild() >= NPC_GIL_NONE && (int)player->GetHeightDifferenceToVob( npc ) > PERC_DIST_INDOOR_HEIGHT ) {
        continue;
      }
#else
      if ( npc->HasVobDetected( player ) && npc->GetAivar( "AIV_ITEMSCHWEIN" ) )
        return false;
#endif

      if ( ogame->GetGuilds()->GetAttitude( npc->guild, player->guild ) == NPC_ATT_FRIENDLY )
        continue;

      if ( npc->IsFriendly( player ) || npc->npcType == TYPE_FRIEND )
        continue;

      if ( !npc->CanSee( player, 0 ) ) {
        if ( ( npc->IsAIState( ZS_Clear ) || npc->IsAIState( ZS_Observe ) ) && npc->IsInRoomWith( player ) )
          return false;

        continue;
      }

#if ENGINE < Engine_G2
      if ( !item->owner && !item->ownerGuild )
        continue;
#endif

      return false;
    }

    return true;
  }

#if ENGINE >= Engine_G2
  bool FocusColor::CanTakeFromRoom( oCItem* item ) {
    oCPortalRoomManager* rooms = ogame->GetPortalRoomManager();

    if ( !rooms ) return true;

    const zSTRING* portalName = item->GetSectorNameVobIsIn();

    if ( !portalName ) return true;

    int portalIndex = rooms->GetPortalRoomIndex( *portalName );

    if ( portalIndex == Invalid ) return true;

    oCPortalRoom* portalRoom = rooms->portals[portalIndex];

    if ( !portalRoom ) return true;

    int roomGuild = portalRoom->GetOwnerGuild();

    if ( !roomGuild ) return true;

    int att = ogame->GetGuilds()->GetAttitude( roomGuild, player->guild );

    if ( att == NPC_ATT_FRIENDLY ) return true;

    return false;
  }

  int FocusColor::GetAbsolutionLevel( oCNpc* slf ) {
    static const zCPar_Symbol* NPCTYPE_OCAMBIENT = parser->GetSymbol( "NPCTYPE_OCAMBIENT" );
    static const zCPar_Symbol* NPCTYPE_OCMAIN = parser->GetSymbol( "NPCTYPE_OCMAIN" );
    static const zCPar_Symbol* NPCTYPE_BL_AMBIENT = parser->GetSymbol( "NPCTYPE_BL_AMBIENT" );
    static const zCPar_Symbol* NPCTYPE_BL_MAIN = parser->GetSymbol( "NPCTYPE_BL_MAIN" );

    static const zCPar_Symbol* ABSOLUTIONLEVEL_OldCamp = parser->GetSymbol( "ABSOLUTIONLEVEL_OldCamp" );
    static const zCPar_Symbol* ABSOLUTIONLEVEL_City = parser->GetSymbol( "ABSOLUTIONLEVEL_City" );
    static const zCPar_Symbol* ABSOLUTIONLEVEL_Monastery = parser->GetSymbol( "ABSOLUTIONLEVEL_Monastery" );
    static const zCPar_Symbol* ABSOLUTIONLEVEL_Farm = parser->GetSymbol( "ABSOLUTIONLEVEL_Farm" );
    static const zCPar_Symbol* ABSOLUTIONLEVEL_BL = parser->GetSymbol( "ABSOLUTIONLEVEL_BL" );

    if ( ( NPCTYPE_OCAMBIENT && slf->npcType == NPCTYPE_OCAMBIENT->single_intdata )
      || ( NPCTYPE_OCMAIN && slf->npcType == NPCTYPE_OCMAIN->single_intdata ) ) {
      if ( slf->guild == NPC_GIL_PALADIN || slf->guild == NPC_GIL_MILIZ || slf->guild == NPC_GIL_VOLK )
        if ( ABSOLUTIONLEVEL_OldCamp ) return ABSOLUTIONLEVEL_OldCamp->single_intdata;
    }
    else if ( slf->guild == NPC_GIL_PALADIN || slf->guild == NPC_GIL_MILIZ || slf->guild == NPC_GIL_VOLK ) {
      if ( ABSOLUTIONLEVEL_City ) return ABSOLUTIONLEVEL_City->single_intdata;
    }
    else if ( slf->guild == NPC_GIL_FEUERKREIS || slf->guild == NPC_GIL_NOVIZE ) {
      if ( ABSOLUTIONLEVEL_Monastery ) return ABSOLUTIONLEVEL_Monastery->single_intdata;
    }
    else if ( slf->guild == NPC_GIL_BAUERN ) {
      if ( ABSOLUTIONLEVEL_Farm ) return ABSOLUTIONLEVEL_Farm->single_intdata;
    }
    else if ( ( NPCTYPE_BL_AMBIENT && slf->npcType == NPCTYPE_BL_AMBIENT->single_intdata )
      || ( NPCTYPE_BL_MAIN && slf->npcType == NPCTYPE_BL_MAIN->single_intdata ) ) {
      if ( ABSOLUTIONLEVEL_BL ) return ABSOLUTIONLEVEL_BL->single_intdata;
    }

    return 0;
  }

  bool FocusColor::HasReasonToKill( oCNpc* slf ) {
    if ( slf->GetAivar( "AIV_NpcSawPlayerCommit" ) == CRIME_MURDER ) return true;
    int AttackReason = slf->GetAivar( "AIV_ATTACKREASON" );
    if ( AttackReason == 13 ) return true;
    if ( AttackReason == 14 ) return true;
    if ( AttackReason == 15 ) return true;
    if ( AttackReason == 17 ) return true;
    if ( AttackReason == 18 ) return true;
    if ( AttackReason == 19 ) return true;
    if ( slf->GetAivar( "AIV_DropDeadAndKill" ) ) return true;

    return false;
  }
#endif

  zCOLOR FocusColor::NpcColor( oCNpc* npc ) {
    if ( npc->attribute[NPC_ATR_HITPOINTS] <= 0 ) {
      bool invEmpty = false;
#if ENGINE <= Engine_G2
      invEmpty = npc->IsInventoryEmpty( true, false );
#else
      invEmpty = npc->IsInventoryEmpty( true, true );
#endif
      if ( invEmpty )
        return zCOLOR( 175, 175, 175 );
      else
        return colDefault;
    }

    static const int ZS_Attack = parser->GetIndex( "ZS_Attack" );
    static const int ZS_ReactToDamage = parser->GetIndex( "ZS_ReactToDamage" );

#if ENGINE >= Engine_G2
    if ( npc->IsHostile( player ) && npc->GetPermAttitude( player ) == NPC_ATT_HOSTILE
      || ( npc->enemy == player && npc->IsAIState( ZS_Attack ) && HasReasonToKill( npc ) ) )
      return zCOLOR( 255, 0, 0 );

    if ( npc->IsAngry( player ) || ( npc->enemy == player && npc->IsAIState( ZS_Attack ) ) )
      return zCOLOR( 255, 180, 0 );

    int day, hour, min;
    ogame->GetTime( day, hour, min );

    if ( npc->GetAivar( "AIV_NpcSawPlayerCommit" )
      && !( npc->GetAivar( "AIV_NpcSawPlayerCommit" ) < CRIME_MURDER && npc->GetAivar( "AIV_NpcSawPlayerCommitDay" ) < day - 2 )
      && !( npc->GetAivar( "AIV_CrimeAbsolutionLevel" ) < GetAbsolutionLevel( npc ) ) )
      return zCOLOR( 255, 180, 0 );
#else
    if ( ( npc->IsHostile( player ) && npc->GetPermAttitude( player ) == NPC_ATT_HOSTILE )
      || ( npc->enemy == player && npc->IsAIState( ZS_Attack ) && npc->GetAivar( "AIV_ATTACKREASON" ) ) )
      return zCOLOR( 255, 0, 0 );

    if ( ( npc->IsAngry( player ) || npc->enemy == player ) && ( npc->IsAIState( ZS_Attack ) || npc->IsAIState( ZS_ReactToDamage ) ) )
      return zCOLOR( 255, 180, 0 );
#endif

    if ( npc->IsAIState( ZS_ReactToDamage ) )
      return colDefault;

    if ( npc->GetAivar( "AIV_PARTYMEMBER" ) )
      return zCOLOR( 51, 235, 255 );

    if ( ( npc->IsFriendly( player ) || npc->npcType == TYPE_FRIEND ) )
      return zCOLOR( 0, 255, 0 );

    if ( ogame->GetGuilds()->GetAttitude( npc->guild, player->guild ) == NPC_ATT_FRIENDLY )
      return zCOLOR( 175, 255, 175 );

    return colDefault;
  }

  zCOLOR FocusColor::LockableColor( oCMobLockable* lockable ) {
    if ( lockable->locked ) {
      if ( lockable->keyInstance.Length() && lockable->pickLockStr.Length() ) {
        if ( player->IsInInv( lockable->keyInstance, 1 ) ) {
          return zCOLOR( 225, 100, 200 );
        }
        else {
          return zCOLOR( 255, 135, 150 );
        }
      }
      else if ( lockable->keyInstance.Length() ) {
        if ( player->IsInInv( lockable->keyInstance, 1 ) ) {
          return zCOLOR( 200, 0, 200 );
        }
        else {
          return zCOLOR( 255, 20, 20 );
        }
      }
      else if ( lockable->pickLockStr.Length() )
        return zCOLOR( 255, 175, 0 );
      else
        return zCOLOR( 75, 75, 75 );
    }

    if ( oCMobContainer* container = lockable->CastTo<oCMobContainer>() )
      if ( container->containList.GetNumInList() )
        return zCOLOR( 30, 220, 30 );
      else
        return zCOLOR( 175, 175, 175 );

    return colDefault;
  }

  zCOLOR FocusColor::ItemColor( oCItem* item ) {
#if ENGINE >= Engine_G2
    if ( item->HasFlag( ITM_FLAG_DROPPED ) )
      return colDefault;
#endif

    if ( item->IsOwnedByNpc( player->GetInstance() ) )
      return colDefault;

    if ( item->IsOwnedByGuild( player->guild ) )
      return colDefault;

#if ENGINE >= Engine_G2
    if ( CanTakeFromRoom( item ) )
      return colDefault;
#endif

    if ( CanStealNow( item ) )
      return colDefault;

    return zCOLOR( 255, 200, 100 );
  }

  zCOLOR FocusColor::InterColor( oCMobInter* inter ) {
    if ( !inter->onStateFuncName.Length() )
      return colDefault;

    if ( inter->GetScemeName() != "BOOK" )
      return colDefault;

    if ( playerStatus.KnowStateFunc( inter ) )
      return colDefault;

    return zCOLOR( 30, 220, 30 );
  }

  zCOLOR FocusColor::GetFocusColor( zCVob* vob ) {
    if ( !TYPE_FRIEND || !CRIME_MURDER )
      InitData();

    if ( Options::ColorLockables )
      if ( oCMobLockable* lockable = vob->CastTo<oCMobLockable>() )
        return LockableColor( lockable );

    if ( Options::ColorNpcs )
      if ( oCNpc* npc = vob->CastTo<oCNpc>() )
        return NpcColor( npc );

    if ( Options::ColorItems )
      if ( oCItem* item = vob->CastTo<oCItem>() )
        return ItemColor( item );

    if ( Options::ColorInter )
      if ( oCMobInter* inter = vob->CastTo<oCMobInter>() )
        return InterColor( inter );

    return colUnknown;
  }

  zSTRING FocusColor::GetName( zCVob* vob ) {
    if ( oCMobLockable* lockable = vob->CastTo<oCMobLockable>() )
      return lockable->GetName();

    if ( oCNpc* npc = vob->CastTo<oCNpc>() )
      return npc->name[0];

    if ( oCItem* item = vob->CastTo<oCItem>() )
      return item->name;

    if ( oCMobInter* inter = vob->CastTo<oCMobInter>() )
      return inter->GetName();

    return "";
  }

  bool FocusColor::TryPrintFocus( int& x, int& y, zSTRING name, zCVob* vob ) {
    // Scripted icon conditions can print recursively or remove their NPC.
    vobOnScreen = true;
    vob->AddRef();
    // A mod supplying its own name color must get the engine's original Print
    // call. Keep independent icons and optional target placement active.
    const bool interactive = vob->CastTo<oCMobInter>() && !vob->CastTo<oCMobLockable>();
    const bool nativeName = Locked( interactive ? Feature::UnreadBookstands : Feature::FocusColors );
    zCOLOR col = nativeName ? colUnknown : GetFocusColor( vob );
    if ( col.GetDescription() == colUnknown.GetDescription() )
      col = screen->fontColor;

    if ( focusView == nullptr ) {
      focusView = new zCView( 0, 0, 8192, 8192 );
      screen->InsertItem( focusView );
    }
    else {
      focusView->ClrPrintwin();
    }

    oCNpc* npc = vob->CastTo<oCNpc>();
    bool showPickpocket = false;
    bool showXpReward = false;
    if ( npc && npc->attribute[NPC_ATR_HITPOINTS] > 0 ) {
#if ENGINE >= Engine_G2
      showPickpocket = Options::ShowPickpocketIcon && playerStatus.CanPickpocketNpc( npc );
#endif
      showXpReward = Options::ShowHumanNpcXpRewardIcon && playerStatus.IsHumanNpcEligibleForXpReward( npc );
    }

    if ( npc && !npc->GetHomeWorld() ) {
      vob->Release();
      return true;
    }

    FocusNameLayout nameLayout;
    nameLayout.textWidth = focusView->FontSize( name );
    nameLayout.fontY = focusView->FontY();
    const int iconCount = static_cast<int>( showPickpocket ) + static_cast<int>( showXpReward );
    const int iconSize = static_cast<int>( nameLayout.fontY * 0.55f );
    nameLayout.iconsWidth = iconCount * ( iconSize + nameLayout.fontY / 10 );
    nameLayout.iconsHeight = iconCount ? screen->any( screen->nax( iconSize ) ) + screen->any( 1 ) + 1 : 0;

    if ( playerStatus.focusBar && ogame
      && playerStatus.focusBar->Matches( ogame->focusBar ) && npc && npc->attribute[NPC_ATR_HITPOINTS] > 0 ) {
      playerStatus.focusBar->NeedAdjustPosition( x, y, npc, nameLayout );
      if ( !Locked( Feature::ShowEnemyBarAboveHim ) )
        playerStatus.focusBar->GetFocusNamePosition( x, y );
    }

    if ( !nativeName ) {
      if ( ogame->hpBar )
        col.alpha = ogame->hpBar->alpha;
      focusView->SetFontColor( col );
      focusView->Print( x, y, name );
    }
    TryAddIcons( x, y, name, showPickpocket, showXpReward );

    vob->Release();
    return !nativeName;
  }

  void FocusColor::TryAddIcons( int x, int y, zSTRING name, bool showPickpocket, bool showXpReward ) {
    int iconNr = 1;
    int startX = x + focusView->FontSize( name );
    int margin = static_cast<int>( focusView->FontY() * 0.1f );
    int size = static_cast<int>( focusView->FontY() * 0.55f );

#if ENGINE >= Engine_G2
    if ( showPickpocket ) {
      zCOLOR color = zCOLOR( 241, 196, 15, ( ogame->hpBar ? ogame->hpBar->alpha : 255 ) );
      zSTRING texture = "LABEL_MONEY"; // https://game-icons.net/1x1/delapouite/two-coins.html
      IconInfo icon = IconInfo( startX + margin * iconNr + size * ( iconNr - 1 ), y, size, color, texture );
      ++iconNr;
    }
#endif
    if ( showXpReward ) {
      zCOLOR color = zCOLOR( 108, 69, 186, ( ogame->hpBar ? ogame->hpBar->alpha : 255 ) );
      zSTRING texture = "ICON_PUNCH"; // https://game-icons.net/1x1/lorc/punch.html
      IconInfo icon = IconInfo( startX + margin * iconNr + size * ( iconNr - 1 ), y, size, color, texture );
      ++iconNr;
    }
  }

  bool FocusColor::CanPrintFocus( zCView* view, int& x, int& y, const zSTRING& text ) {
    if ( !player || playerHelper.IsInInfo() || view == focusColor.focusView || focusColor.vobOnScreen )
      return false;

    zCVob* vob = player->GetFocusVob();
    if ( !vob ) return false;

    zSTRING name = GetName( vob );
    if ( text != name + "\n" && text != name + " (locked)\n" )
      return false;

    return focusColor.TryPrintFocus( x, y, text, vob );
  }

  void FocusColor::Clear() {
    if ( focusView )
      vobOnScreen = false;

    del( focusView );
  }

  void FocusColor::Loop() {
    if ( focusView ) {
      focusView->ClrPrintwin();
    }

    vobOnScreen = false;

    zCVob* vob = player->GetFocusVob();
    if ( !vob || quickSave->IsBusy() || ogame->IsOnPause() ) {
      Clear();
      return;
    }
  }
}
