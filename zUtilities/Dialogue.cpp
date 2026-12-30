// Supported with union (c) 2020 Union team
// Union SOURCE file

namespace GOTHIC_ENGINE {
  int choiceTextLine = 0;

  static bool UseAlternativeDialogueBoxes() {
    return Options::AlternativeDialogueBoxes && !Locked( Feature::AlternativeDialogueBoxes );
  }

  HOOK Hook_zCViewPrint_Blit PATCH( &zCViewPrint::Blit, &zCViewPrint::Blit_Union );
  void zCViewPrint::Blit_Union() {
    if ( !UseAlternativeDialogueBoxes() || this != oCInformationManager::GetInformationManager().DlgChoice ) {
      THISCALL( Hook_zCViewPrint_Blit )( );
      return;
    }

    auto position = VirtualPosition;
    auto size = VirtualSize;
    if ( VirtualPosition.X != 0 ) {
      VirtualPosition.X = 0;
      SetVirtualPosition( VirtualPosition );
    }

    if ( VirtualSize.X != 8192 ) {
      VirtualSize.X = 8192;
      SetVirtualSize( VirtualSize );
    }

    choiceTextLine = 0;
    THISCALL( Hook_zCViewPrint_Blit )( );
    if ( VirtualSize.X != size.X )
      SetVirtualSize( size );
    if ( VirtualPosition.X != position.X )
      SetVirtualPosition( position );
  }

  HOOK Hook_zCViewPrint_BlitTextCharacters PATCH( &zCViewPrint::BlitTextCharacters, &zCViewPrint::BlitTextCharacters_Union );
  void zCViewPrint::BlitTextCharacters_Union( zCViewText2* a1, zCFont* a2, zCOLOR& a3 ) {
    if ( !UseAlternativeDialogueBoxes() || this != oCInformationManager::GetInformationManager().DlgChoice ) {
      THISCALL( Hook_zCViewPrint_BlitTextCharacters )( a1, a2, a3 );
      return;
    }

    const auto position = a1->PixelPosition;
    int vx = VirtualSize.X / 2 - screen->FontSize( a1->Text ) / 2;
    int px = screen->nax( vx );
    a1->PixelPosition.X = px;

    bool offLimits = VirtualSize.Y - SizeMargin[0].Y - SizeMargin[1].Y - screen->FontY() * ( ListTextLines.GetNumInList() + 1 ) < 0;
    if ( !offLimits ) {
      int vy = VirtualSize.Y / 2 - screen->FontY() / 2 * ListTextLines.GetNumInList();
      vy += screen->FontY() * choiceTextLine;
      choiceTextLine++;

      int py = screen->nay( vy );
      a1->PixelPosition.Y = py;
    }

    THISCALL( Hook_zCViewPrint_BlitTextCharacters )( a1, a2, a3 );
    a1->PixelPosition = position;
  }

  HOOK Hook_zCView_DialogMessageCXY PATCH( &zCView::DialogMessageCXY, &zCView::DialogMessageCXY_Union );
  void zCView::DialogMessageCXY_Union( zSTRING const& a1, zSTRING const& a2, float a3, zCOLOR& a4 ) {
    if ( !UseAlternativeDialogueBoxes() || !playerHelper.IsInInfo() ) {
      THISCALL( Hook_zCView_DialogMessageCXY )( a1, a2, a3, a4 );
      return;
    }

    const int x = vposx, y = vposy, width = vsizex;
    if ( y < 2048 ) {
      SetPos( 0, 0 );
      SetSize( 8192, vsizey );
    }

    THISCALL( Hook_zCView_DialogMessageCXY )( a1, a2, a3, a4 );
    if ( y < 2048 ) {
      SetPos( x, y );
      SetSize( width, vsizey );
    }
  }
}