#ifndef HARNESS_HPP
#define HARNESS_HPP

#include <bzfsAPI.h>
#include <functional>
#include <generator>
#include <map>
#include <optional>
#include <ranges>
#include <source_location>
#include <string>
#include <string_view>
#include <vector>

namespace harness {
  class Test;

  struct NextTick {};

  using Steps = std::generator<NextTick>;
  using Scenario = Steps (*)(Test *test);

  struct Score {
    int wins;
    int losses;

    bool operator==(const Score &) const = default;
  };

  struct Message {
    int from;
    int to;
    bz_eTeamType team;
    std::string text;

    bool operator==(const Message &) const = default;
  };

  class Bot final : public bz_ServerSidePlayerHandler {
  public:
    Bot(std::string_view botCallsign, bz_eTeamType botTeam);

    Bot(const Bot &) = delete;

    Bot(Bot &&) = delete;

    Bot &operator=(const Bot &) = delete;

    Bot &operator=(Bot &&) = delete;

    ~Bot() override;

    void added(int player) override;

    void spawn() const;

    void command(const std::string &text, int channel) const;

    [[nodiscard]] int id() const;

    [[nodiscard]] Score score() const;

    [[nodiscard]] std::string flag() const;

  private:
    std::string callsign;
    bz_eTeamType team;
  };

  class Test : public bz_Plugin {
  public:
    explicit Test(std::map<std::string, Scenario, std::less<>> namedScenarios);

    const char *Name() final;

    void Init(const char *config) final;

    void Cleanup() final;

    void Event(bz_EventData *eventData) final;

    void expect(bool condition, std::source_location location = std::source_location::current());

    std::vector<Message> takeMessages();

  private:
    void advance();

    void finish();

    std::map<std::string, Scenario, std::less<>> scenarios;
    std::string name;
    std::optional<Steps> steps;
    std::optional<std::ranges::iterator_t<Steps>> step;
    std::vector<Message> messages;
    int checks = 0;
    int failures = 0;
    bool finished = false;
  };

  Score teamScore(bz_eTeamType team);

  bz_Plugin *plugin();

  Steps ignoresOtherEvents(Test *test);
}

#endif
