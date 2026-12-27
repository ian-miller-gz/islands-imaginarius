// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "../cartridge.hpp"
#include "tools.pose.lay.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::POSE;

auto scaled(const Window &window, Whole level) -> Window {
  const Integer half = Integer(1) << level;
  return {
    {floored(window.from.x, half) - 1, floored(window.from.y, half) - 1},
    {floored(window.to.x + half - 1, half) + 1,
     floored(window.to.y + half - 1, half) + 1}};
}

auto shared(const Window &one, const Window &other) -> Window {
  return {
    {std::max(one.from.x, other.from.x), std::max(one.from.y, other.from.y)},
    {std::min(one.to.x, other.to.x), std::min(one.to.y, other.to.y)}};
}

auto tasks(
  const Held &held, const Picture &rest, const Lie &lie, const Window &view)
  -> Vector<Task> {
  const Picture &full = held.rest.pictures.front();
  const Vector<Whole> near =
    met(rest.size, ::shared(view, ::scaled(lie.within, rest.level)));
  Vector<Task> tasks;
  const auto add = [&](Whole layer, Flag veil, const Vector<Whole> &tiles) {
    for (const Whole tile : tiles) tasks.push_back({layer, veil, tile});
  };
  if (held.taking != Taking::LAYERS && held.body.pictures.front().selection)
    add(
      NONE, true, held.taking == Taking::OUTLINE ? near : met(rest.size, view));
  for (const Whole number : held.layers) {
    const Layer &layer = PICTURE::layer(full, number);
    const Flag whole = held.taking == Taking::LAYERS;
    if (!whole || bodied(full, layer)) add(place(rest, number), false, near);
    if (whole && veiled(full, layer))
      add(place(rest, number), true, met(rest.size, view));
  }
  return tasks;
}

}  // namespace

auto PHOTO::TOOLS::POSE::laid(
  const Held &held, const Lie &lie, Whole level, const Window *view,
  const WORK::Share &share) -> Picture {
  Picture after = held.rest.pictures[level];
  const Window all = window(after.size);
  const Vector<Task> tasks =
    ::tasks(held, after, lie, view ? ::shared(*view, all) : all);
  const Lay lay = begin(held, lie, level);
  Vector<Made> made(tasks.size());
  share(tasks.size(), [&](Whole one) {
    const Task &task = tasks[one];
    if (task.veil)
      made[one].shade = shade(lay, task.layer, task.tile);
    else
      made[one].tile = tile(lay, task.layer, task.tile);
    return true;
  });
  put(after, tasks, made);
  return after;
}
