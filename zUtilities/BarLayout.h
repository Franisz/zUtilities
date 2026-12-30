// The engine owns each bar. The wrapper only owns its overlays and layout changes.
#include <memory>

namespace GOTHIC_ENGINE {
  class BarLayout {
    // Restore only the geometry we still own on this particular engine view.
    struct Geometry {
      int x, y, width, height;

      explicit Geometry( const oCViewStatusBar& view )
        : x( view.vposx ), y( view.vposy ), width( view.vsizex ), height( view.vsizey ) {}
    };
    Geometry original;
    Geometry applied;
    bool moved = false;
    bool resized = false;
    const bool lockedAtInit;

  protected:
    oCViewStatusBar* const bar;
    const Feature position;

    BarLayout( oCViewStatusBar* view, Feature id )
      : original( *view ), applied( *view ), lockedAtInit( Locked( id ) ), bar( view ), position( id ) {}

    void SetBarPos( int x, int y ) {
      if ( Locked( position ) )
        return;
      if ( !moved || bar->vposx != applied.x || bar->vposy != applied.y ) {
        original.x = bar->vposx;
        original.y = bar->vposy;
      }
      bar->SetPos( x, y );
      applied.x = bar->vposx;
      applied.y = bar->vposy;
      moved = true;
    }

    void SetBarSize( int width, int height ) {
      if ( Locked( position ) )
        return;
      if ( !resized || bar->vsizex != applied.width || bar->vsizey != applied.height ) {
        original.width = bar->vsizex;
        original.height = bar->vsizey;
      }
      bar->SetSize( width, height );
      applied.width = bar->vsizex;
      applied.height = bar->vsizey;
      resized = true;
    }

  public:
    bool Matches( const oCViewStatusBar* view ) const { return view == bar; }
    bool LockChanged() const { return Locked( position ) != lockedAtInit; }

    void RestoreGeometry( oCViewStatusBar* liveBar ) {
      if ( !liveBar || !Matches( liveBar ) )
        return;

      if ( moved && bar->vposx == applied.x && bar->vposy == applied.y )
        bar->SetPos( original.x, original.y );
      if ( resized && bar->vsizex == applied.width && bar->vsizey == applied.height )
        bar->SetSize( original.width, original.height );
    }
  };

  template<class T>
  static void ReleaseBar( std::unique_ptr<T>& wrapper, oCViewStatusBar* view ) {
    if ( wrapper ) {
      wrapper->Clear();
      wrapper->RestoreGeometry( view );
      wrapper.reset();
    }
  }

  template<class T>
  static void UpdateBar( std::unique_ptr<T>& wrapper, oCViewStatusBar* view ) {
    if ( !view ) {
      ReleaseBar( wrapper, view );
      return;
    }
    if ( wrapper && ( !wrapper->Matches( view ) || wrapper->LockChanged() ) )
      ReleaseBar( wrapper, view );
    if ( !wrapper ) {
      wrapper = std::make_unique<T>( view );
      wrapper->Init();
    }
    wrapper->Loop();
  }
}
