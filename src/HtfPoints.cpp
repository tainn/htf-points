#include <bzfsAPI.h>

namespace {
  class HtfPoints final : public bz_Plugin {
  public:
    const char *Name() override;

    void Init(const char *config) override;

    void Cleanup() override;

    void Event(bz_EventData *eventData) override;
  };
}

BZ_PLUGIN(HtfPoints)

const char *HtfPoints::Name() {
  return PLUGIN_NAME;
}

void HtfPoints::Init(const char * /*config*/) {
  Register(bz_eCaptureEvent);
}

void HtfPoints::Cleanup() {
  Flush();
}

void HtfPoints::Event(bz_EventData *eventData) {
  const auto *capture = dynamic_cast<const bz_CTFCaptureEventData_V1 *>(eventData);

  if (capture == nullptr) {
    return;
  }

  const int player = capture->playerCapping;
  const bz_eTeamType team = bz_getPlayerTeam(player);

  if (team != capture->teamCapped) {
    return;
  }

  bz_incrementPlayerWins(player, 1);
  bz_incrementTeamWins(team, 1);
  bz_incrementTeamLosses(team, -1);

  bz_sendTextMessage(BZ_SERVER, player, "You gain a point for capturing your own flag!");
}
