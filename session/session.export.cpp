// SPDX-License-Identifier: AGPL-3.0-or-later
#include <chrono>
#include <utility>

#include "../export.hpp"
#include "../work.hpp"
#include "session.export.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using namespace PHOTO::SESSION::EXPORT;

using Clock = std::chrono::steady_clock;

constexpr std::chrono::milliseconds SPELL{100};

void spelled(Making &making) {
  const auto until = Clock::now() + ::SPELL;
  while (!making.ended && Clock::now() < until) making.ended = turn(making);
}

auto lost(const Making &making) -> Flag {
  const auto *format = PHOTO::EXPORT::format(making.last.choice.format);
  return format->lost != nullptr && format->lost(making.coding.picture);
}

void landed(const Held &making) {
  std::erase(standing().making, making);
  Sent *one = sent(making->document);
  if (making->answer == FILING::DONE && one != nullptr) {
    one->last = making->last;
    standing().used = making->last.choice;
    std::erase_if(
      one->wrote, [&](const Wrote &other) { return other.own == making->own; });
    one->wrote.push_back({making->own, making->stand});
  }
  FILING::land(
    {.kind = FILING::EXPORTED,
     .answer = making->answer,
     .document = making->document,
     .path = making->last.path,
     .lost = ::lost(*making)});
}

void asked(const Held &making) {
  WORK::SAVES::ask(
    {.turn = [making] { return ::spelled(*making), true; },
     .land = [making] { (making->ended ? ::landed : ::asked)(making); },
     .drop = nullptr});
}

}  // namespace

void PHOTO::SESSION::EXPORT::write(
  Whole document, const String &path, const Choice &choice, Flag replace) {
  Sent *one = sent(document);
  const auto *format = PHOTO::EXPORT::format(choice.format);
  if (one == nullptr || format == nullptr || EXPORT::making(document)) return;
  const auto making = std::make_shared<Making>();
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  Hand had = hand(picture, choice);
  still();
  making->document = document;
  making->coding = {picture, choice, had.whole, had.sized};
  making->file = std::move(had.file);
  making->last = {FILING::ended(path, format->ending), choice};
  making->own = DISK::followed(making->last.path);
  making->replace = replace;
  making->wrote = one->wrote;
  one->asked = making->last;
  standing().making.push_back(making);
  FILING::begin(FILING::EXPORTED);
  ::asked(making);
}

void PHOTO::SESSION::EXPORT::halt(Whole document) {
  if (const Held one = EXPORT::making(document)) one->halted = true;
}
