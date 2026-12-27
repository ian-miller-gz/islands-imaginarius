// SPDX-License-Identifier: AGPL-3.0-or-later
#include "file.hpp"

#include <algorithm>
#include <string>

#include "../../work.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole SHOWN = 140;
constexpr Float HUNDRED = 100.0f;
constexpr Float PATIENT = 0.25f;

struct Kind {
  SESSION::FILE::Kind kind = SESSION::FILE::OPENED;
  STRING::Hot note = "";
};
constexpr Kind KINDS[] = {
  {SESSION::FILE::OPENED, "note.opening"},
  {SESSION::FILE::SAVED, "note.saving"},
  {SESSION::FILE::EXPORTED, "note.exporting"}};

auto parts(SESSION::FILE::Kind kind) -> Vector<String> {
  if (kind == SESSION::FILE::SAVED) return {};
  const Float way = kind == SESSION::FILE::OPENED
                      ? SESSION::FILE::GET::opening()
                      : SESSION::EXPORT::GET::done();
  const Float done = std::clamp(way, 0.0f, 1.0f);
  return {std::to_string(Whole(done * ::HUNDRED))};
}

Float since = 0.0f;
Flag noted = false;

void turned() {
  FILE::chosen();
  FILE::landed();
  FILE::working();
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = FILE::NAME, .stage = HEAD, .turn = SESSION::FILE::turn}) &&
  VIEWS::offer(
    Turn{.name = FILE::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::FILE::working() {
  const auto *at = std::ranges::find_if(::KINDS, [](const Kind &one) {
    return SESSION::FILE::GET::working(one.kind) > 0;
  });
  const Flag idle = at == std::end(::KINDS) || *WORK::ACTS::GET::note() != '\0';
  ::since = idle ? 0.0f : ::since + VIEWS::GET::seconds();
  const Flag late = ::since >= ::PATIENT;
  if (late) FOOT::note(FOOT::WORKING, at->note, ::parts(at->kind));
  if (!late && ::noted) FOOT::lower(FOOT::WORKING);
  ::noted = late;
}
