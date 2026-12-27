// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "modify.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot BARE = "note.unselected";

Whole numbers = 0;

}  // namespace

auto PHOTO::VIEWS::MODIFY::trial() -> Trial& {
  static Trial one;
  return one;
}

auto PHOTO::VIEWS::MODIFY::begin(EDGE::Act act, STRING::Hot name) -> Flag {
  static_cast<void>(drop());
  const Whole front = DOCUMENTS::GET::front();
  if (!DOCUMENTS::GET::picture(front).selection) {
    FOOT::note(FOOT::TOLD, ::BARE);
    return false;
  }
  trial() = {
    .document = front, .act = act, .name = name, .number = ++::numbers};
  return true;
}

void PHOTO::VIEWS::MODIFY::show(Float number) {
  trial().asked = number;
  trial().shows = true;
}

void PHOTO::VIEWS::MODIFY::rest() { trial().shows = false; }

void PHOTO::VIEWS::MODIFY::land(Float number) {
  trial().asked = number;
  trial().lands = true;
}

auto PHOTO::VIEWS::MODIFY::drop() -> Flag {
  const Trial last = std::exchange(trial(), {});
  if (last.document == 0) return false;
  ANTS::hide(last.document, ANTS::HAND);
  if (last.works) static_cast<void>(WORK::ACTS::halt(last.document));
  return true;
}
