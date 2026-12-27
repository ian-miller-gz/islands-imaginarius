// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace HANDS = TOOLS::HANDLES;

constexpr STRING::Hot NAME = "transform";
constexpr STRING::Hot MODED = "transform mode <mode>";
constexpr STRING::Hot TURNED =
  "transform turn <half | right | left | across | down>";

struct Word {
  STRING::Hot word = "";
  HANDS::Mode mode = HANDS::FREE;
};
constexpr Word WORDS[] = {
  {"free", HANDS::FREE},       {"scale", HANDS::SCALE},
  {"rotate", HANDS::ROTATE},   {"skew", HANDS::SKEW},
  {"distort", HANDS::DISTORT}, {"perspective", HANDS::PERSPECTIVE}};

struct Once {
  STRING::Hot word = "", act = "";
  double across = 1, down = 1, degrees = 0;
};
constexpr Once ONCE[] = {
  {"half", "act.turn.half", 1, 1, 180},
  {"right", "act.turn.right", 1, 1, 90},
  {"left", "act.turn.left", 1, 1, -90},
  {"across", "act.flip.across", -1, 1, 0},
  {"down", "act.flip.down", 1, -1, 0}};

void turned(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  for (const Once &one : ::ONCE)
    if (said.size() == 3 && said[2] == one.word)
      return TRANSFORM::once(
        DOCUMENTS::GET::front(),
        RESAMPLE::times(
          RESAMPLE::turn(one.degrees), RESAMPLE::scale(one.across, one.down)),
        one.act);
  COMMANDS::refused(session, ::TURNED);
}

void told(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  String line = "transform none";
  if (TRANSFORM::GET::standing(front)) {
    const HANDS::Box box = TRANSFORM::GET::box();
    line = "transform box";
    for (const auto &[x, y] : box.corners)
      line += std::format(" {:.2f},{:.2f}", x, y);
    line += std::format(" middle {:.2f},{:.2f}", box.middle.x, box.middle.y);
  }
  session.print(line);
}

void raised(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == 1)
    return TRANSFORM::raise(DOCUMENTS::GET::front(), HANDS::FREE);
  for (const Word &one : ::WORDS)
    if (said.size() == 3 && said[2] == one.word)
      return TRANSFORM::raise(DOCUMENTS::GET::front(), one.mode);
  COMMANDS::refused(session, ::MODED);
}

template <auto (*ACT)()->Flag>
void ended(SHELL::Session &session) {
  if (!ACT()) COMMANDS::refused(session, "no box stands");
}

const Flag filed =
  COMMANDS::offer({::NAME, "", "Stands the box round the layer", ::raised}) &&
  COMMANDS::offer({::NAME, "mode", ::MODED, ::raised}) &&
  COMMANDS::offer({::NAME, "turn", ::TURNED, ::turned}) &&
  COMMANDS::offer({::NAME, "box", "Prints the box that stands", ::told}) &&
  COMMANDS::offer(
    {::NAME, "apply", "Lands the box", ::ended<TRANSFORM::apply>}) &&
  COMMANDS::offer(
    {::NAME, "cancel", "Leaves all as it was", ::ended<TRANSFORM::cancel>});

}  // namespace
