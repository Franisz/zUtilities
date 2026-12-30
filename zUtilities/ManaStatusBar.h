// Supported with union (c) 2020 Union team
// Union HEADER file

namespace GOTHIC_ENGINE {
  class ManaStatusBar : public StatusBar {

  public:
    explicit ManaStatusBar( oCViewStatusBar* view );
    virtual bool Init() override;
  };
}