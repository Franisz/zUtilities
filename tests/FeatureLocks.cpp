// Run from the repository root in an x86 Visual Studio developer prompt.
// cl /nologo /EHsc /std:c++17 /W4 /WX /Foout/ /Feout/FeatureLocks.exe tests/FeatureLocks.cpp
#include <algorithm>
#include <cassert>
#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

#define GOTHIC_ENGINE Test
#include "../zUtilities/Const.h"

namespace Test {
  // Minimal substitutes for the parser and menu fields used by the plugin.
  struct zSTRING : std::string {
    using std::string::string;
    zSTRING() = default;
    zSTRING( const std::string& value ) : std::string( value ) {}
    bool IsEmpty() const { return empty(); }
    bool CompareI( const char* text ) const {
      return std::equal( begin(), end(), text, text + std::char_traits<char>::length( text ),
        []( unsigned char a, unsigned char b ) { return std::toupper( a ) == std::toupper( b ); } );
    }
    bool CompareMaskedI( const std::string& mask ) const {
      const auto at = mask.find( '*' );
      const auto suffix = mask.substr( at + 1 );
      return size() >= at + suffix.size() && substr( 0, at ) == mask.substr( 0, at )
        && substr( size() - suffix.size() ) == suffix;
    }
  };

  zSTRING operator+( const char* left, const zSTRING& right ) {
    return std::string( left ) + right;
  }

  template<class T>
  struct Array : std::vector<T> {
    int GetNum() const { return static_cast<int>( this->size() ); }
    T* GetArray() { return this->data(); }
  };

  enum { zPAR_TYPE_INT = 2, zPAR_TYPE_STRING = 3, zPAR_FLAG_CONST = 1, zPAR_FLAG_CLASSVAR = 4, zPAR_FLAG_EXTERNAL = 8 };
  struct Symbol {
    zSTRING name;
    int single_intdata = 1;
    int type = zPAR_TYPE_INT;
    int ele = 1;
    int flags = 0;
    Symbol* parent = nullptr;
    void GetValue( int& result, int i ) const {
      assert( i == 0 && type == zPAR_TYPE_INT && ele == 1 && !parent );
      assert( !( flags & ( zPAR_FLAG_CLASSVAR | zPAR_FLAG_EXTERNAL ) ) );
      result = single_intdata;
    }
  };
  struct Parser {
    struct { Array<Symbol*> table; } symtab;
    int searches = 0;

    int GetIndex( const char* name ) {
      ++searches;
      for ( int i = 0; i < symtab.table.GetNum(); ++i )
        if ( symtab.table[i] && symtab.table[i]->name.CompareI( name ) )
          return i;
      return -1;
    }
  };
  Parser game;
  Parser* parser = &game;

  enum { MENU_ITEM_TEXT, MENU_ITEM_CHOICEBOX, IT_EFFECTS_NEXT, Lang_Pol };
  struct { int GetSystemLanguage() { return Lang_Pol; } } Union;
  struct zCMenuItem {
    int m_parType = MENU_ITEM_TEXT;
    int m_parItemFlags = 0;
    zSTRING id, m_parOnChgSetOptionSection, m_parOnChgSetOption;
    zSTRING m_parUserString[4], m_parText[2];
    void SetText( const zSTRING& value, int i, int ) { m_parText[i] = value; }
  };
  struct zCMenuItemChoice : zCMenuItem {
    int ToggleValue_Union( int, int );
  };
  struct zCMenu {
    zSTRING name;
    Array<zCMenuItem*> m_listItems;
  };
  struct oCViewStatusBar {
    int vposx = 1, vposy = 2, vsizex = 3, vsizey = 4, writes = 0;
    void SetPos( int x, int y ) { vposx = x; vposy = y; ++writes; }
    void SetSize( int x, int y ) { vsizex = x; vsizey = y; ++writes; }
  };
}

#include "../zUtilities/FeatureLocks.h"
#include "../zUtilities/BarLayout.h"
#define HOOK static auto
#define PATCH(...) = []( int, int ) { return 1; }
#define THISCALL( hook ) hook
#include "../zUtilities/FeatureMenu.cpp"

namespace Test {
  void TestParser() {
    Symbol symbol{ "ZUTILITIES_DISABLE_LABELITEMS" };
    auto& table = game.symtab.table;
    table.push_back( &symbol );
    FeatureLocks::Refresh();
    assert( game.searches == 0 && !Locked( Feature::LabelItems ) );
    FeatureLocks::Resume();
    assert( Locked( Feature::LabelItems ) && !Locked( Feature::UnreadDocuments ) );
    const int searches = game.searches;
    symbol.single_intdata = 0;
    FeatureLocks::Refresh();
    assert( !Locked( Feature::LabelItems ) && game.searches == searches );
    symbol.single_intdata = -1;
    symbol.flags = zPAR_FLAG_CONST;
    FeatureLocks::Refresh();
    assert( Locked( Feature::LabelItems ) );
    symbol.type = zPAR_TYPE_STRING;
    FeatureLocks::Refresh();
    assert( !Locked( Feature::LabelItems ) );
    symbol.type = zPAR_TYPE_INT;
    symbol.ele = 2;
    FeatureLocks::Refresh();
    assert( !Locked( Feature::LabelItems ) );
    symbol.ele = 1;
    for ( int flag : { zPAR_FLAG_CLASSVAR, zPAR_FLAG_EXTERNAL } ) {
      symbol.flags = flag;
      FeatureLocks::Refresh();
      assert( !Locked( Feature::LabelItems ) );
    }
    symbol.flags = 0;
    symbol.parent = &symbol;
    FeatureLocks::Refresh();
    assert( !Locked( Feature::LabelItems ) );

    FeatureLocks::Suspend();
    const int beforeLoad = game.searches;
    table[0] = nullptr;
    FeatureLocks::Refresh();
    assert( game.searches == beforeLoad );
    Symbol next{ "ZUTILITIES_DISABLE_LogBookColoring" };
    table[0] = &next;
    FeatureLocks::Resume();
    assert( !Locked( Feature::LabelItems ) && Locked( Feature::LogBookColoring ) );
    parser = nullptr;
    FeatureLocks::Refresh();
    assert( FeatureLocks::current.none() );
    parser = &game;
    FeatureLocks::Refresh();
    assert( Locked( Feature::LogBookColoring ) );
    table.clear();
    FeatureLocks::Refresh();
    assert( FeatureLocks::current.none() );
  }

  void TestCatalogue() {
    std::set<std::string> symbols;
    std::set<std::string> options;
    size_t index = 0;
    for ( const auto& binding : FeatureLocks::bindings ) {
      const std::string name = binding.symbol;
      assert( name.find( "ZUTILITIES_DISABLE_" ) == 0 );
      assert( symbols.insert( name ).second );
      Symbol flag{ name };
      game.symtab.table.push_back( &flag );
      FeatureLocks::Resume();
      assert( FeatureLocks::current.count() == 1 && FeatureLocks::current.test( index++ ) );
      flag.single_intdata = 0;
      FeatureLocks::Refresh();
      assert( FeatureLocks::current.none() );
      game.symtab.table.clear();
      for ( auto option : binding.menuOptions )
        if ( option )
          assert( options.insert( option ).second );
    }
    static_assert( static_cast<size_t>( Feature::Count ) == 16, "Review public API changes" );
    assert( symbols.size() == static_cast<size_t>( Feature::Count ) );

    std::ifstream docs( "MOD_FEATURES.md" );
    assert( docs );
    std::string line;
    while ( std::getline( docs, line ) ) {
      if ( line.find( "| `ZUTILITIES_" ) == 0 )
        assert( symbols.erase( line.substr( 3, line.find( '`', 3 ) - 3 ) ) == 1 );
    }
    assert( symbols.empty() );

    std::ifstream menu( "vdf-include/SYSTEM/AUTORUN/ZUTILITIES.D" );
    assert( menu );
    const std::set<std::string> expected{
      "ShowEnemyBarAboveHim", "CenterInvItems", "LabelItems", "ColorInter",
      "ActivateUsedMunition", "LogBookColoring", "LogBookSortTopics", "ColorNpcs",
      "ColorItems", "ColorLockables", "AlternativeDialogueBoxes", "RememberLockCombination",
      "RemoveEmptyBodies", "TrampleMeatbugs"
    };
    assert( options == expected );
    zCMenuItemChoice item;
    item.id = "ZUTILITIES:MENUITEM_OPT_PAGE3_CHOICE";
    item.m_parOnChgSetOptionSection = "ZUTILITIES";
    item.m_parType = MENU_ITEM_CHOICEBOX;
    FeatureLocks::current.set();
    size_t count = 0;
    while ( std::getline( menu, line ) ) {
      if ( line.find( "onchgsetoption " ) == std::string::npos )
        continue;
      const auto first = line.find( '"' ) + 1;
      const auto id = line.substr( first, line.rfind( '"' ) - first );
      item.m_parOnChgSetOption = id;
      const bool supported = options.erase( id ) != 0;
      assert( FeatureMenu::IsLockedChoice( item ) == supported );
      ++count;
    }
    assert( options.empty() && count > 0 );
    FeatureLocks::current.reset();
    std::cout << index << " feature IDs, " << count << " menu bindings checked\n";
  }

  void TestMenu() {
    zCMenu menu;
    menu.name = "ZUTILITIES:MENU_OPT_PAGE3";
    zCMenuItem title, label;
    title.id = "ZUTILITIES:MENUITEM_OPT_PAGE3_HEADLINE";
    title.m_parText[0] = "Settings";
    title.m_parUserString[1] = "Pozycja";
    label.m_parText[0] = "Enemy bar";
    label.m_parItemFlags = IT_EFFECTS_NEXT;
    zCMenuItemChoice choice;
    choice.id = "ZUTILITIES:MENUITEM_OPT_PAGE3_SHOWENEMYBARABOVEHIM_CHOICE";
    choice.m_parOnChgSetOptionSection = "ZUTILITIES";
    choice.m_parOnChgSetOption = "ShowEnemyBarAboveHim";
    choice.m_parType = MENU_ITEM_CHOICEBOX;
    choice.m_parText[0] = "Off|On";
    menu.m_listItems.push_back( &title );
    menu.m_listItems.push_back( &label );
    menu.m_listItems.push_back( &choice );

    Symbol hp{ "ZUTILITIES_DISABLE_HealthBarPos" }, enemy{ "ZUTILITIES_DISABLE_ShowEnemyBarAboveHim", 0 };
    game.symtab.table.push_back( &hp );
    game.symtab.table.push_back( &enemy );
    FeatureLocks::Resume();
    FeatureMenu::Update( menu );
    assert( title.m_parText[0] == "[X] Zablokowane przez mod - Pozycja HP" );
    assert( label.m_parText[0] == "Enemy bar" && choice.ToggleValue_Union( 1, 1 ) == 1 );
    enemy.single_intdata = 1;
    FeatureLocks::Refresh();
    FeatureMenu::Update( menu );
    FeatureMenu::Update( menu );
    assert( label.m_parText[0] == "[X] Enemy bar" && choice.ToggleValue_Union( 1, 1 ) == 0 );
    assert( choice.m_parText[0] == "Off|On" );
    choice.m_parOnChgSetOptionSection = "OTHER";
    assert( choice.ToggleValue_Union( 1, 1 ) == 1 );
    choice.m_parOnChgSetOptionSection = "ZUTILITIES";
    game.symtab.table.clear();
    FeatureLocks::Resume();
    FeatureMenu::Update( menu );
    assert( title.m_parText[0] == "Settings" && label.m_parText[0] == "Enemy bar" );
    assert( choice.ToggleValue_Union( 1, 1 ) == 1 );
  }

  struct TestBar : BarLayout {
    static Feature feature;
    static int overlays;
    explicit TestBar( oCViewStatusBar* view ) : BarLayout( view, feature ) { SetBarSize( 10, 20 ); }
    void Init() { ++overlays; }
    void Loop() { SetBarPos( 30, 40 ); }
    void Clear() { --overlays; }
  };
  Feature TestBar::feature;
  int TestBar::overlays = 0;

  void TestBars() {
    for ( Feature id : { Feature::HealthBarPos, Feature::ManaBarPos, Feature::SwimBarPos, Feature::ShowEnemyBarAboveHim } ) {
      TestBar::feature = id;
      Symbol flag{ FeatureLocks::bindings[static_cast<size_t>( id )].symbol };
      game.symtab.table.push_back( &flag );
      oCViewStatusBar view;
      std::unique_ptr<TestBar> wrapper;
      FeatureLocks::Resume();
      UpdateBar( wrapper, &view );
      assert( wrapper && view.writes == 0 && TestBar::overlays == 1 );
      ReleaseBar( wrapper, &view );
      flag.single_intdata = 0;
      FeatureLocks::Refresh();
      UpdateBar( wrapper, nullptr );
      assert( !wrapper );
      UpdateBar( wrapper, &view );
      UpdateBar( wrapper, &view );
      assert( TestBar::overlays == 1 && view.vposy == 40 && view.vsizey == 20 );
      flag.single_intdata = 1;
      FeatureLocks::Refresh();
      UpdateBar( wrapper, &view );
      assert( wrapper && TestBar::overlays == 1 && view.vposy == 2 && view.vsizey == 4 );
      const int writes = view.writes;
      UpdateBar( wrapper, &view );
      assert( view.writes == writes );

      flag.single_intdata = 0;
      FeatureLocks::Refresh();
      UpdateBar( wrapper, &view );
      assert( view.vsizey == 20 );
      view.SetPos( 99, 100 );
      ReleaseBar( wrapper, &view );
      assert( view.vposx == 99 && view.vsizey == 4 );
      UpdateBar( wrapper, &view );
      oCViewStatusBar replacement;
      ReleaseBar( wrapper, &replacement );
      assert( replacement.writes == 0 && view.vposx == 30 && TestBar::overlays == 0 );
      game.symtab.table.clear();
    }
  }
}

int main() {
  Test::TestParser();
  Test::TestCatalogue();
  Test::TestMenu();
  Test::TestBars();
  std::cout << "Feature lock checks passed\n";
}
