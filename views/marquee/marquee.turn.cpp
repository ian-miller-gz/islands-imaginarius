// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <string_view>

#include "../../session.hpp"
#include "../../work.hpp"
#include "marquee.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MARQUEE::Act;
using MARQUEE::act;
using PICTURE::Mask;
using PICTURE::Size;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SELECT = MARQUEE::SELECT;

constexpr Whole QUICK = 500'000;
constexpr Whole DRAWN = 105;

auto freehand(const Act &now, Size size) -> Mask {
  const Mask line = SELECT::traced(now.path, size);
  SELECT::Figure figure = MARQUEE::figure(now);
  figure.smooth = false;
  figure.feather = 0.0f;
  if (SELECT::cost(figure, size) > ::QUICK) return line;
  return PICTURE::added(
    line, PICTURE::bits(SELECT::made(figure, size, WORK::CREW::share(0.0f))));
}

auto drawn(const Act &now, Size size) -> Mask {
  if (!MARQUEE::boxed(now.tool)) return ::freehand(now, size);
  const SELECT::Box box = MARQUEE::extent(now);
  return std::string_view(now.tool) == MARQUEE::ELLIPSE
           ? SELECT::ellipse(box, size)
           : SELECT::rectangle(box, size);
}

void outlined(Act &now) {
  if (!MARQUEE::meant(now)) return ANTS::hide(now.document, ANTS::HAND);
  if (now.join == SELECT::NEW) SELECTION::cover(now.document);
  if (!now.stale) return;
  const Size size = DOCUMENTS::GET::picture(now.document).size;
  const Mask mask = ::drawn(now, size);
  ANTS::show(
    now.document, ANTS::HAND,
    std::make_shared<const PICTURE::Cover>(PICTURE::cover(mask)));
  now.stale = false;
}

auto joined(Act &now) -> Flag {
  const Whole document = now.document;
  if (!MARQUEE::meant(now)) {
    if (!now.landed && now.join == SELECT::NEW) SELECTION::none(document);
    return true;
  }
  const Size size = DOCUMENTS::GET::picture(document).size;
  if (now.made && now.made->size != size) now.made = nullptr;
  if (!now.made) MARQUEE::make(now);
  if (!now.made) return false;
  SELECTION::take(document, *now.made, now.join);
  return true;
}

void turned() {
  Act &now = act();
  if (now.document == 0) return;
  ::outlined(now);
  if (now.opened && !now.released) return;
  now.opened = !now.work && SELECTION::vacant(now.document);
  if (!now.opened || !now.released || !::joined(now)) return;
  static_cast<void>(MARQUEE::drop());
}

const Flag filed = VIEWS::offer(
  Turn{.name = "marquee", .stage = TURN, .rank = ::DRAWN, .turn = ::turned});

}  // namespace

auto PHOTO::VIEWS::MARQUEE::meant(const Act &act) -> Flag {
  if (act.dragged || act.landed) return act.dragged;
  return boxed(act.tool) && act.choice.rule.style == SELECT::FIXED;
}

auto PHOTO::VIEWS::MARQUEE::extent(const Act &act) -> SELECT::Box {
  return boxed(act.tool) ? SELECT::box(act.from, act.to, act.choice.rule)
                         : SELECT::box(act.path);
}
