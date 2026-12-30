// Supported with union (c) 2020 Union team
// Union HEADER file

namespace GOTHIC_ENGINE {
  class SwimStatusBar : public StatusBar {

  protected:
    virtual zSTRING GetBarValue() override;

  public:
    explicit SwimStatusBar( oCViewStatusBar* view );
    virtual bool Init() override;
  };
}