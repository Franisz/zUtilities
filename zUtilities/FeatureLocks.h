// Included once per engine by Headers.h.
#include <bitset>

namespace GOTHIC_ENGINE {
  enum class Feature {
#define ZU_FEATURE( id, ... ) id,
#include "FeatureList.inl"
#undef ZU_FEATURE
    Count
  };

  namespace FeatureLocks {
    struct Binding {
      const char* symbol;
      const char* menuOptions[3];
      int index;
    };

    static Binding bindings[] = {
#define ZU_FEATURE( id, ... ) { "ZUTILITIES_DISABLE_" #id, { __VA_ARGS__ }, -1 },
#include "FeatureList.inl"
#undef ZU_FEATURE
    };

    using Mask = std::bitset<static_cast<size_t>( Feature::Count )>;
    static Mask current;

    // The game parser is a fixed engine global. Its table can be rebuilt in place.
    // Never hold a zCPar_Symbol* across calls, including a load of the same world.
    static bool ready = false;
    static int boundCount = -1;
    static const void* boundTable = nullptr;

    static void Suspend() {
      ready = false;
      current.reset();
      boundCount = -1;
      boundTable = nullptr;
    }

    static void Refresh() {
      if ( !ready )
        return;

      const int count = parser ? parser->symtab.table.GetNum() : 0;
      const auto table = count ? parser->symtab.table.GetArray() : nullptr;
      if ( !table ) {
        current = {};
        boundCount = -1;
        boundTable = nullptr;
        return;
      }

      const bool rebind = count != boundCount || table != boundTable;
      boundCount = count;
      boundTable = table;
      Mask next;
      for ( size_t i = 0; i < next.size(); ++i ) {
        auto& binding = bindings[i];
        if ( rebind )
          binding.index = parser->GetIndex( binding.symbol );
        if ( binding.index < 0 || binding.index >= count )
          continue;

        auto* sym = table[binding.index];
        if ( !sym || sym->name.IsEmpty() || !sym->name.CompareI( binding.symbol ) ) {
          boundCount = -1;
          continue;
        }
        if ( sym->type != zPAR_TYPE_INT || sym->ele != 1 || sym->parent
          || ( sym->flags & ( zPAR_FLAG_CLASSVAR | zPAR_FLAG_EXTERNAL ) ) )
          continue;

        int value = 0;
        sym->GetValue( value, 0 );
        if ( value != 0 )
          next.set( i );
      }
      current = next;
    }

    static void Resume() {
      ready = true;
      boundCount = -1;
      Refresh();
    }
  }

  static bool Locked( Feature id ) {
    return FeatureLocks::current.test( static_cast<size_t>( id ) );
  }
}
