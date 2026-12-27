// SPDX-License-Identifier: AGPL-3.0-or-later
#include "transform.pull.hpp"

#include <string_view>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRANSFORM::act;
using TRANSFORM::Act;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace POSE = TOOLS::POSE;

void opened() {
  Act &now = act();
  const POSED::Answer answer =
    POSED::open(now.document, TRANSFORM::NAME, {.outline = now.outline});
  if (answer == POSED::REFUSED) return TRANSFORM::clear();
  if (answer == POSED::WAIT) return;
  now.opened = true;
  POSED::keep();
}

auto ours() -> Flag {
  return POSED::GET::standing() &&
         std::string_view(POSED::GET::whose()) == TRANSFORM::NAME;
}

}  // namespace

auto PHOTO::VIEWS::TRANSFORM::act() -> Act & {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::TRANSFORM::choice() -> Choice & {
  static Choice one;
  return one;
}

auto PHOTO::VIEWS::TRANSFORM::ready() -> Flag {
  return act().document != 0 && act().ready && !act().once;
}

void PHOTO::VIEWS::TRANSFORM::begin(const Act &wanted) {
  static_cast<void>(apply());
  if (!DOCUMENTS::GET::stands(wanted.document)) return;
  const PICTURE::Bar bar = POSE::barred(
    DOCUMENTS::GET::picture(wanted.document), {.outline = wanted.outline},
    false);
  if (bar.layer != NONE && (bar.locked || !bar.made))
    return DOCUMENTS::refuse(wanted.document, bar);
  if (bar.made && bends(wanted.mode)) return ask(wanted.document, wanted.mode);
  act() = wanted;
  act().even = bar.made;
  if (!wanted.once) ROSTER::lend(&options());
  ::opened();
}

void PHOTO::VIEWS::TRANSFORM::turn() {
  Act &now = act();
  if (now.document == 0) return;
  if (!now.opened) return ::opened();
  if (!::ours()) return clear();
  if (!POSED::GET::ready()) return;
  if (!now.ready) {
    now.start = now.box = TOOLS::HANDLES::box(POSED::GET::held().box);
    now.shown = now.box.corners;
    now.ready = true;
  }
  if (!now.once) return laid(), show();
  change(TOOLS::HANDLES::about(now.box, now.once->about));
  static_cast<void>(apply());
}

void PHOTO::VIEWS::TRANSFORM::clear() {
  act() = {};
  ROSTER::lend(nullptr);
}

void PHOTO::VIEWS::TRANSFORM::once(
  Whole document, const PICTURE::Matrix &about, const String &act) {
  if (!GET::standing(document))
    return begin({.document = document, .once = Once{about, act}});
  if (ready()) change(TOOLS::HANDLES::about(TRANSFORM::act().box, about));
}

auto PHOTO::VIEWS::TRANSFORM::GET::standing(Whole document) -> Flag {
  return document != 0 && act().document == document;
}

auto PHOTO::VIEWS::TRANSFORM::GET::box() -> TOOLS::HANDLES::Box {
  return act().box;
}
