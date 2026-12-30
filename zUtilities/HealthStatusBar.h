// Supported with union (c) 2020 Union team
// Union HEADER file

namespace GOTHIC_ENGINE {
  class HealthStatusBar : public StatusBar {
  public:
    explicit HealthStatusBar( oCViewStatusBar* view );
    virtual bool Init() override;
  };
}