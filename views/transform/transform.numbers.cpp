// SPDX-License-Identifier: AGPL-3.0-or-later
#include "transform.sheet.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRANSFORM::choice;
using TRANSFORM::Numbers;

void linked(Numbers &now, const Numbers &then) {
  if (now.w != then.w && then.w != 0)
    now.h = then.h * now.w / then.w;
  else if (now.h != then.h && then.h != 0)
    now.w = then.w * now.h / then.h;
}

}  // namespace

auto PHOTO::VIEWS::TRANSFORM::taken() -> PICTURE::Size {
  const auto &[from, to] = POSED::GET::held().box;
  return {Whole(to.x - from.x), Whole(to.y - from.y)};
}

auto PHOTO::VIEWS::TRANSFORM::numbers() -> std::optional<Numbers> {
  if (!ready()) return std::nullopt;
  return TOOLS::HANDLES::told(act().box, taken());
}

auto PHOTO::VIEWS::TRANSFORM::values() -> SHEET::Values {
  const Numbers now = numbers().value_or(Numbers{});
  SHEET::Values values(READING + 1);
  for (const Part &part : PARTS) values[part.field] = Float(now.*part.number);
  values[LINKED] = choice().linked ? 1.0f : 0.0f;
  values[READING] = Float(choice().reading);
  return values;
}

void PHOTO::VIEWS::TRANSFORM::set(const SHEET::Values &values) {
  const SHEET::Values from = TRANSFORM::values();
  choice() = {values[LINKED] > 0.0f, Whole(values[READING])};
  const std::optional<Numbers> then = numbers();
  if (!then) return;
  Numbers now = *then;
  Flag changed = false;
  for (const Part &part : PARTS) {
    if (from[part.field] == values[part.field]) continue;
    now.*part.number = double(values[part.field]);
    changed = true;
  }
  if (choice().linked) ::linked(now, *then);
  if (changed) renumber(TOOLS::HANDLES::typed(act().box, now, taken()));
}
