// Supported with union (c) 2020 Union team
// Union SOURCE file

namespace GOTHIC_ENGINE {
  oCNpc* playerTrfCopy = nullptr;

  HOOK Hook_oCNpc_CopyTransformSpellInvariantValuesTo PATCH( &oCNpc::CopyTransformSpellInvariantValuesTo, &oCNpc::CopyTransformSpellInvariantValuesTo_Union );
  void oCNpc::CopyTransformSpellInvariantValuesTo_Union( oCNpc* npc ) {
    if ( this == player )
      playerTrfCopy = this;

    THISCALL( Hook_oCNpc_CopyTransformSpellInvariantValuesTo )(npc);
  }

  // Inspiration @G2-Ucieczka - https://github.com/TheKetrab/G2-Ucieczka
  HOOK Hook_oCNpc_OnTouch PATCH( &oCNpc::OnTouch, &oCNpc::OnChrzonszcz );
  void oCNpc::OnChrzonszcz( zCVob* vob ) {
    oCNpc* npc = vob->CastTo<oCNpc>();
    zCVisual* visual = vob->GetVisual();

    if ( !npc || !visual || !this->IsSelfPlayer() || !this->IsHuman() || vob == playerTrfCopy || npc->HasFlag( NPC_FLAG_IMMORTAL ) ) {
      THISCALL( Hook_oCNpc_OnTouch )(vob);
      return;
    }

    bool trample = false;

    if ( Options::TrampleMeatbugs && npc->guild == NPC_GIL_MEATBUG && visual->GetVisualName() == "MEATBUG.MDS" ) {
      trample = true;
    }

#if ENGINE >= Engine_G2
    if ( Options::TrampleRats && ( npc->guild == NPC_GIL_GIANT_RAT || npc->guild == NPC_GIL_SHEEP ) ) {
      zSTRING vName = visual->GetVisualName();
      if ( vName == "BLACK_RAT.MDS" || vName == "GIANT_RAT_LITTLE.MDS" ) {
        trample = true;
      }
    }
#endif

    if ( trample ) {
      for ( auto i = 0; i < npc->model_scale.Length(); i++ ) {
        if ( npc->model_scale[i] > 1.0f ) {
          trample = false;
          break;
        }
      }
    }

    if ( !trample ) {
      THISCALL( Hook_oCNpc_OnTouch )(vob);
      return;
    }

    // Kill and Exp
    npc->DoDie( this );
    if ( npc->attribute[NPC_ATR_HITPOINTS] > 0 )
      npc->attribute[NPC_ATR_HITPOINTS] = 0;

    // Sound
    if ( zCSoundFX* snd = zsound->LoadSoundFX( "CS_IAM_UD_FLX_0" + Z randomizer.Random( 1, 5 ) + ".WAV" ) ) {
      zCSoundSystem::zTSound3DParams params;
      zsound->GetSound3DProps( 0, params );
      zsound->PlaySound3D( snd, vob, 0, &params );
      snd->Release();
    }

    //// Blood
    //oCVisualFX::CreateAndPlay( "BFX_PRESET2", npc, nullptr, 0, 0, 0, 0 );

    THISCALL( Hook_oCNpc_OnTouch )(vob);
  }
}