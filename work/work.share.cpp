// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "work.worker.hpp"

namespace {
using namespace PHOTO;

constexpr Whole OPEN = Whole{1} << 32;

auto entered(WORK::Desk &desk) -> Flag {
  Whole gate = desk.gate.load();
  while ((gate & ::OPEN) != 0)
    if (desk.gate.compare_exchange_weak(gate, gate + 1)) return true;
  return false;
}

void call(WORK::Hand &hand) {
  if (!hand.called.exchange(true)) hand.asked.release();
}

void help(const THREADS::Token &token, WORK::Desk &desk, Whole place) {
  WORK::Hand &hand = desk.hands[place];
  while (true) {
    hand.asked.acquire();
    hand.called.store(false);
    if (token.stop_requested()) return;
    if (!::entered(desk)) continue;
    (*desk.each)();
    if (--desk.gate == 0) desk.left.release();
  }
}

void ask(WORK::Desk &desk, Whole place) {
  WORK::Hand &hand = desk.hands[place];
  if (!hand.worker.joinable())
    hand.worker = THREADS::Worker([&desk, place](const THREADS::Token &token) {
      ::help(token, desk, place);
    });
  ::call(hand);
}

}  // namespace

void PHOTO::WORK::together(
  Desk &desk, Whole hands, const std::function<void()> &each) {
  const Whole count = std::min(hands, HANDS);
  desk.each = &each;
  desk.gate.store(::OPEN);
  for (Whole at = 0; at < count; ++at) ::ask(desk, at);
  each();
  if (desk.gate.fetch_sub(::OPEN) != ::OPEN) desk.left.acquire();
}

auto PHOTO::WORK::alone() -> const Share & {
  static const Share share = [](Whole parts, const Part &part) {
    for (Whole at = 0; at < parts; ++at)
      while (!part(at)) continue;
    return true;
  };
  return share;
}

auto PHOTO::WORK::share(Desk &desk, Whole parts, const Part &part) -> Flag {
  if (!desk.threaded) {
    Flag made = true;
    for (Whole at = 0; at < parts; ++at) made = part(at) && made;
    return made;
  }
  THREADS::Shared<Whole> next{0};
  together(desk, std::max<Whole>(parts, 1) - 1, [&] {
    for (Whole at = next++; at < parts; at = next++)
      while (!desk.halted.load() && !part(at)) continue;
  });
  return !desk.halted.load();
}

void PHOTO::WORK::rest(Desk &desk) {
  for (Hand &hand : desk.hands) {
    if (!hand.worker.joinable()) continue;
    hand.worker.request_stop();
    ::call(hand);
    hand.worker.join();
    hand.worker = {};
    hand.called.store(false);
  }
}
