// Each IT_EFFECTS_NEXT label controls the following choice.
// Change only zUtilities labels. Never replace a choice's value or option binding.
namespace GOTHIC_ENGINE {
  namespace FeatureMenu {
    static bool IsLockedChoice( const zCMenuItem& item ) {
      if ( FeatureLocks::current.none() || item.m_parType != MENU_ITEM_CHOICEBOX
        || item.m_parOnChgSetOptionSection != PLUGIN_NAME
        || !item.id.CompareMaskedI( "ZUTILITIES:MENUITEM_OPT_PAGE*" ) )
        return false;

      for ( size_t i = 0; i < FeatureLocks::current.size(); ++i ) {
        if ( !FeatureLocks::current.test( i ) )
          continue;
        for ( auto key : FeatureLocks::bindings[i].menuOptions )
          if ( key && item.m_parOnChgSetOption == key )
            return true;
      }
      return false;
    }

    // User string 3 belongs to this menu item, even if the engine caches the
    // menu across loads. No view pointers or translated labels outlive the item.
    static void SetMarker( zCMenuItem& item, bool locked, const zSTRING& caption ) {
      auto& original = item.m_parUserString[3];
      if ( locked ) {
        if ( original.IsEmpty() )
          original = item.m_parText[0];
        if ( item.m_parText[0] != caption )
          item.SetText( caption, 0, 0 );
      }
      else if ( !original.IsEmpty() ) {
        item.SetText( original, 0, 0 );
        original = "";
      }
    }

    static void Update( zCMenu& menu ) {
      if ( !menu.name.CompareMaskedI( "ZUTILITIES:MENU_OPT_PAGE*" ) )
        return;

      zCMenuItem* title = nullptr;
      bool marked = false;
      for ( int i = 0; i < menu.m_listItems.GetNum(); ++i ) {
        auto* item = menu.m_listItems[i];
        if ( !item || item->m_parType != MENU_ITEM_TEXT )
          continue;
        if ( item->id.CompareMaskedI( "ZUTILITIES:MENUITEM_OPT_PAGE*_HEADLINE" ) ) {
          title = item;
          continue;
        }
        if ( !( item->m_parItemFlags & IT_EFFECTS_NEXT ) || i + 1 >= menu.m_listItems.GetNum() )
          continue;
        auto* choice = menu.m_listItems[i + 1];
        if ( !choice || choice->m_parOnChgSetOptionSection != PLUGIN_NAME )
          continue;

        const bool locked = IsLockedChoice( *choice );
        marked |= locked;
        const auto& original = item->m_parUserString[3];
        SetMarker( *item, locked, locked ? "[X] " + ( original.IsEmpty() ? item->m_parText[0] : original ) : zSTRING() );
      }

      if ( !title )
        return;
      zSTRING message = title->m_parUserString[0];
      if ( message.IsEmpty() )
        message = Union.GetSystemLanguage() == Lang_Pol ? "Zablokowane przez mod" : "Blocked by mod";
      if ( menu.name == "ZUTILITIES:MENU_OPT_PAGE0" )
        marked = FeatureLocks::current.any();

      // These features have no dedicated row in the shipped menu.
      zSTRING detail;
      const auto& strings = title->m_parUserString;
      if ( menu.name == "ZUTILITIES:MENU_OPT_PAGE3" ) {
        if ( Locked( Feature::HealthBarPos ) ) detail += " HP";
        if ( Locked( Feature::ManaBarPos ) ) detail += " Mana";
        if ( Locked( Feature::SwimBarPos ) ) detail += " Swim";
        if ( !detail.IsEmpty() )
          detail = ( strings[1].IsEmpty() ? " Pos." : " " + strings[1] ) + detail;
      }
      if ( menu.name == "ZUTILITIES:MENU_OPT_PAGE2" && Locked( Feature::UnreadDocuments ) )
        detail = strings[2].IsEmpty() ? " UnreadDocuments" : " " + strings[2];
      if ( !detail.IsEmpty() )
        message += " -" + detail;
      SetMarker( *title, marked || !detail.IsEmpty(), "[X] " + message );
    }
  }

  // Also cover a choice that was already selected when the mod changed the flag.
  HOOK Hook_zCMenuItemChoice_ToggleValue PATCH( &zCMenuItemChoice::ToggleValue, &zCMenuItemChoice::ToggleValue_Union );
  int zCMenuItemChoice::ToggleValue_Union( int direction, int step ) {
    if ( FeatureMenu::IsLockedChoice( *this ) )
      return 0;
    return THISCALL( Hook_zCMenuItemChoice_ToggleValue )( direction, step );
  }
}
