// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "transform.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRANSFORM::act;
using TRANSFORM::Act;
using TRANSFORM::Once;

constexpr PICTURE::Reading READINGS[] = {
  PICTURE::BICUBIC, PICTURE::BILINEAR, PICTURE::NEAREST};

std::optional<Once> last;

auto lie() -> PICTURE::Matrix {
  return RESAMPLE::matrix(POSED::GET::held().box, act().box.corners);
}

void remembered() {
  const Act &now = act();
  if (now.outline) return;
  if (now.once) return void(::last = now.once);
  const auto [x, y] = now.start.middle;
  ::last = {RESAMPLE::about(::lie(), {-x, -y}), TRANSFORM::ACT};
}

auto ended(auto &&land) -> Flag {
  if (act().document == 0) return false;
  if (!act().ready || act().box.corners == act().start.corners)
    return TRANSFORM::cancel();
  act().pulled = false;
  TRANSFORM::laid();
  ::remembered();
  const String name = act().outline ? TRANSFORM::OUTLINED : TRANSFORM::ACT;
  land(act().once ? act().once->act : name);
  TRANSFORM::clear();
  return true;
}

}  // namespace

void PHOTO::VIEWS::TRANSFORM::laid() {
  PICTURE::Reading reading = ::READINGS[choice().reading];
  if (act().pulled && reading == PICTURE::BICUBIC) reading = PICTURE::BILINEAR;
  Act &now = act();
  if (now.shown == now.box.corners && now.read == reading) return;
  now.shown = now.box.corners;
  now.read = reading;
  POSED::show(TOOLS::POSE::lie(POSED::GET::held(), ::lie(), reading));
}

auto PHOTO::VIEWS::TRANSFORM::apply() -> Flag {
  return ::ended([](const String &name) { POSED::land(name); });
}

void PHOTO::VIEWS::TRANSFORM::settle() {
  static_cast<void>(::ended(
    [](const String &name) { static_cast<void>(POSED::settle(name)); }));
}

auto PHOTO::VIEWS::TRANSFORM::cancel() -> Flag {
  if (act().document == 0) return false;
  if (act().opened) static_cast<void>(POSED::drop());
  clear();
  return true;
}

auto PHOTO::VIEWS::TRANSFORM::GET::again() -> Flag {
  return ::last.has_value();
}

void PHOTO::VIEWS::TRANSFORM::again(Whole document) {
  if (::last) once(document, ::last->about, ::last->act);
}
