#pragma once

#include <cstdint>
#include <memory>
#include <string>

#include "activities/Activity.h"
#include "network/PhonePortal.h"
#include "util/WebSession.h"

class CrossPointWebServer;

// Brings up the e-Minimal web UI for the Dictionaries page (opened from
// Settings > Manage Dictionaries) and shows the QR codes that open it. First
// the same choice File Transfer offers: Join a Network (the standard WiFi
// screen; the phone must be on that network too) or Create Hotspot (the shared
// one). Once the radio has been up, leaving restarts silently to Settings.
class DictionaryPortalActivity final : public Activity {
 public:
  DictionaryPortalActivity(GfxRenderer& renderer, MappedInputManager& mappedInput);
  ~DictionaryPortalActivity() override;

  void onEnter() override;
  void onExit() override;
  void loop() override;
  void render(RenderLock&&) override;
  // HTTP (and DNS on the hotspot) are answered from loop().
  bool skipLoopDelay() override;
  bool preventAutoSleep() override;

 private:
  // Choosing: the choice or WiFi screen is on top; this one paints nothing.
  enum class Phase : uint8_t { Choosing, Starting, Running, Error };

  const char* title() const;
  void openChoice();
  void onModeChosen(bool hotspot);
  void startHotspot();
  void onJoined(const std::string& ssid, const std::string& ip);
  bool startServer();
  void showPage(const std::string& ip, const std::string& ssid, bool hotspot);
  void fail(const char* what);

  GfxRenderer::Orientation previousOrientation = GfxRenderer::Orientation::Portrait;

  std::unique_ptr<CrossPointWebServer> webServer;
  PhonePortal portal;
  WebSession session;  // access token and code for this run
  Phase phase = Phase::Choosing;
  // The radio came on: leaving restarts.
  bool radioUsed = false;
  // Written under a RenderLock; render() reads them.
  bool onHotspot = false;
  std::string pageUrl;
  std::string pageQrUrl;  // pageUrl plus the access token
  std::string pageAlt;
  std::string networkName;
};
