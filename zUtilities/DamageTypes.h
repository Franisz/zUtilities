// Included once per Gothic engine by Headers.h.
#include <map>

namespace GOTHIC_ENGINE {
  namespace DamageTypes {
    struct Style {
      zSTRING icon;
      zCOLOR color;
    };

    static constexpr int FirstCustomFlag = 1 << oEDamageIndex_MAX;
    static constexpr const char* UnknownIcon = "DMGICON_UNKNOWN"; // https://game-icons.net/1x1/lorc/scar-wound.html
    static std::map<unsigned long, Style> styles;

    static unsigned char ColorChannel( int value ) {
      return static_cast<unsigned char>( max( 0, min( value, 255 ) ) );
    }

    static void Register( const zSTRING& icon, unsigned long flag, int r, int g, int b ) {
      if ( icon.IsEmpty() || flag == 0 || ( flag & ( flag - 1 ) ) != 0 )
        return;

      styles[flag] = { icon, zCOLOR( ColorChannel( r ), ColorChannel( g ), ColorChannel( b ) ) };
    }

    static void RegisterDefaults() {
      styles.clear();
      Register( UnknownIcon,       oEDamageType_Barrier, 240, 220, 194 );
      Register( "DMGICON_BLUNT",   oEDamageType_Blunt,   255, 218, 121 ); // https://game-icons.net/1x1/lorc/cross-mark.html
      Register( "DMGICON_EDGE",    oEDamageType_Edge,    240, 220, 194 ); // https://game-icons.net/1x1/lorc/ragged-wound.html
      Register( "DMGICON_FIRE",    oEDamageType_Fire,    230, 126, 34  ); // https://game-icons.net/1x1/lorc/burning-embers.html
      Register( "DMGICON_FLY",     oEDamageType_Fly,     107, 244, 255 ); // https://game-icons.net/1x1/lorc/fluffy-trefoil.html
      Register( "DMGICON_MAGIC",   oEDamageType_Magic,   224, 86,  253 ); // https://game-icons.net/1x1/delapouite/polar-star.html
      Register( "DMGICON_POINT",   oEDamageType_Point,   211, 255, 117 ); // https://game-icons.net/1x1/skoll/bullseye.html
      Register( "DMGICON_FALL",    oEDamageType_Fall,    191, 222, 255 ); // https://game-icons.net/1x1/sbed/falling.html
    }

    static int __cdecl RegisterExternal() {
      zSTRING icon;
      int damageType, r, g, b;
      // Daedalus pushes arguments from left to right.
      parser->GetParameter( b );
      parser->GetParameter( g );
      parser->GetParameter( r );
      parser->GetParameter( damageType );
      parser->GetParameter( icon );

      if ( damageType >= FirstCustomFlag )
        Register( icon, static_cast<unsigned long>( damageType ), r, g, b );
      return 0;
    }

    static const Style& ByIndex( int index ) {
      if ( index >= 0 && index < oEDamageIndex_MAX ) {
        const auto it = styles.find( 1UL << index );
        if ( it != styles.end() )
          return it->second;
      }

      static const Style fallback{ UnknownIcon, zCOLOR( 255, 255, 255 ) };
      return fallback;
    }

    static const Style* FindCustom( unsigned long damageTypes ) {
      if ( damageTypes < FirstCustomFlag || damageTypes == static_cast<unsigned long>( oEDamageType_ForceDWORD ) )
        return nullptr;

      // Custom flags have no effective-damage slots. Prefer the lowest registered flag.
      for ( auto it = styles.lower_bound( FirstCustomFlag ); it != styles.end(); ++it ) {
        if ( damageTypes & it->first )
          return &it->second;
      }
      return nullptr;
    }
  }
}
