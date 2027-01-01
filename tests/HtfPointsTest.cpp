#include "Harness.hpp"

#include <bzfsAPI.h>
#include <vector>

namespace {
  using harness::Bot;
  using harness::Message;
  using harness::Score;
  using harness::Steps;
  using harness::teamScore;
  using harness::Test;

  Steps awardsOwnFlag(Test *test) {
    const Bot red{"red", eRedTeam};
    const Bot green{"green", eGreenTeam};
    test->expect(bz_givePlayerFlag(red.id(), "R*", true));
    test->expect(bz_triggerFlagCapture(red.id(), eGreenTeam, eRedTeam));
    co_yield {};

    test->expect(red.score() == Score{.wins = 1, .losses = 0});
    test->expect(teamScore(eRedTeam) == Score{.wins = 1, .losses = 0});
    test->expect(teamScore(eGreenTeam) == Score{.wins = 0, .losses = 0});
    test->expect(test->takeMessages() == std::vector{
                                             Message{
                                                 .from = BZ_SERVER,
                                                 .to = red.id(),
                                                 .team = eNoTeam,
                                                 .text = "You gain a point for capturing your own flag!",
                                             },
                                         });
  }

  Steps leavesEnemyFlagAlone(Test *test) {
    const Bot red{"red", eRedTeam};
    const Bot green{"green", eGreenTeam};
    test->expect(bz_givePlayerFlag(red.id(), "G*", true));
    test->expect(bz_triggerFlagCapture(red.id(), eRedTeam, eGreenTeam));
    co_yield {};

    test->expect(red.score() == Score{.wins = 0, .losses = 0});
    test->expect(teamScore(eRedTeam) == Score{.wins = 1, .losses = 0});
    test->expect(teamScore(eGreenTeam) == Score{.wins = 0, .losses = 1});
    test->expect(test->takeMessages().empty());
  }

  class HtfPointsTest final : public Test {
  public:
    HtfPointsTest()
        : Test{{
              {"awards-own-flag", awardsOwnFlag},
              {"leaves-enemy-flag-alone", leavesEnemyFlagAlone},
              {"ignores-other-events", harness::ignoresOtherEvents},
          }} {
    }
  };
}

BZ_PLUGIN(HtfPointsTest)
