#include "Harness.hpp"

#include <bzfsAPI.h>
#include <functional>
#include <iterator>
#include <map>
#include <print>
#include <source_location>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

void playerAlive(int playerIndex);
void parseServerCommand(const char *message, int playerIndex, int sourceChannel);

namespace harness {
  namespace {
    constexpr float TICK_INTERVAL = 0.01F;
  }

  Bot::Bot(const std::string_view botCallsign, const bz_eTeamType botTeam) : callsign{botCallsign}, team{botTeam} {
    bz_addServerSidePlayer(this);
    joinGame();
  }

  Bot::~Bot() {
    bz_removeServerSidePlayer(playerID, this);
  }

  void Bot::added(int /*player*/) {
    setPlayerData(callsign.c_str(), "", "harness", team);
  }

  void Bot::spawn() const {
    playerAlive(playerID);
  }

  void Bot::command(const std::string &text, const int channel) const {
    parseServerCommand(text.c_str(), playerID, channel);
  }

  int Bot::id() const {
    return playerID;
  }

  Score Bot::score() const {
    return {.wins = bz_getPlayerWins(playerID), .losses = bz_getPlayerLosses(playerID)};
  }

  std::string Bot::flag() const {
    const char *flag = bz_getPlayerFlag(playerID);
    return flag == nullptr ? "" : flag;
  }

  Test::Test(std::map<std::string, Scenario, std::less<>> namedScenarios) : scenarios{std::move(namedScenarios)} {
  }

  const char *Test::Name() {
    return "harness";
  }

  void Test::Init(const char *config) {
    name = config;
    MaxWaitTime = TICK_INTERVAL;
    Register(bz_eTickEvent);
    Register(bz_eRawChatMessageEvent);
  }

  void Test::Cleanup() {
    Flush();
  }

  void Test::Event(bz_EventData *eventData) {
    if (const auto *chat = dynamic_cast<const bz_ChatEventData_V1 *>(eventData); chat != nullptr) {
      messages.emplace_back(chat->from, chat->to, chat->team, chat->message.c_str());
    } else if (!finished) {
      advance();
    }
  }

  void Test::expect(const bool condition, const std::source_location location) {
    ++checks;

    if (!condition) {
      ++failures;
      std::println("FAILED {}:{}", location.file_name(), location.line());
    }
  }

  std::vector<Message> Test::takeMessages() {
    return std::exchange(messages, {});
  }

  void Test::advance() {
    if (step.has_value()) {
      ++*step;
    } else {
      steps.emplace(scenarios.at(name)(this));
      step.emplace(steps->begin());
    }

    if (*step == std::default_sentinel) {
      finish();
    }
  }

  void Test::finish() {
    finished = true;
    step.reset();
    steps.reset();
    std::println("{} {}: {} checks, {} failures", checks > 0 && failures == 0 ? "PASSED" : "FAILED", name, checks,
                 failures);
    bz_shutdown();
  }

  Score teamScore(const bz_eTeamType team) {
    return {.wins = bz_getTeamWins(team), .losses = bz_getTeamLosses(team)};
  }

  bz_Plugin *plugin() {
    return bz_getPlugin(PLUGIN_NAME);
  }

  Steps ignoresOtherEvents(Test *test) {
    bz_EventData event{bz_eNullEvent};
    plugin()->Event(&event);
    co_yield {};
    test->expect(test->takeMessages().empty());
  }
}
