// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../bake.hpp"
#include "tools.vector.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto empty(const Window &window) -> Flag {
  return window.to.x <= window.from.x || window.to.y <= window.from.y;
}

auto joined(const Window &one, const Window &other) -> Window {
  if (::empty(one)) return other;
  if (::empty(other)) return one;
  return {
    {std::min(one.from.x, other.from.x), std::min(one.from.y, other.from.y)},
    {std::max(one.to.x, other.to.x), std::max(one.to.y, other.to.y)}};
}

auto reach(const Rule &rule, Size size) -> Window {
  const Window whole{{0, 0}, {Integer(size.w), Integer(size.h)}};
  if (rule == nullptr) return {};
  if (RECIPE::VECTOR::figure(rule->name) == nullptr) return whole;
  const Window box = RECIPE::VECTOR::reach(*rule);
  return {
    {std::max(box.from.x, whole.from.x), std::max(box.from.y, whole.from.y)},
    {std::min(box.to.x, whole.to.x), std::min(box.to.y, whole.to.y)}};
}

auto baked(
  const Picture &picture, const Rule &rule, Flag kept, const Window &window,
  const WORK::Share &share) -> Picture {
  const auto work = BAKE::begin(picture, {.rule = rule, .kept = kept}, &window);
  share(
    BAKE::parts(*work), [&](Whole part) { return BAKE::turn(*work, part); });
  return BAKE::done(*work);
}

}  // namespace

auto PHOTO::TOOLS::VECTOR::added(
  const Picture &picture, Form form, const String &name, const Rule &rule,
  const WORK::Share &share) -> Picture {
  Picture after = STACK::made(picture, form, rule).after;
  if (after.layers.size() == picture.layers.size()) return picture;
  const String typed = STACK::typed(name);
  if (!typed.empty())
    after.layers[place(after, after.aimed)].facts.name = typed;
  return remade(after, rule, share);
}

auto PHOTO::TOOLS::VECTOR::remade(
  const Picture &picture, const Rule &rule, const WORK::Share &share)
  -> Picture {
  const Whole at = place(picture, picture.aimed);
  if (at == NONE) return picture;
  const Window window = ::joined(
    ::reach(picture.layers[at].rule, picture.size),
    ::reach(rule, picture.size));
  if (!::empty(window)) return ::baked(picture, rule, true, window, share);
  Picture after = picture;
  after.layers[at].rule = rule;
  return after;
}

auto PHOTO::TOOLS::VECTOR::laid(
  const Picture &picture, const Rule &rule, const WORK::Share &share)
  -> Picture {
  const Window window = ::reach(rule, picture.size);
  if (::empty(window)) return picture;
  return ::baked(picture, rule, false, window, share);
}
