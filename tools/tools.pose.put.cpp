// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>

#include "../cartridge.hpp"
#include "tools.pose.lay.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::POSE;

auto alike(const Vector<Task> &tasks, Whole first) -> Whole {
  Whole past = first;
  while (past < tasks.size() && tasks[past].layer == tasks[first].layer &&
         tasks[past].veil == tasks[first].veil)
    ++past;
  return past;
}

auto joined(
  const Tiles &tiles, const Vector<Task> &tasks, const Vector<Made> &made,
  Whole one, Whole past) -> Tiles {
  Vector<Patch> patches;
  for (; one < past; ++one)
    patches.push_back({tasks[one].tile, made[one].tile});
  return with(tiles, patches);
}

auto joined(
  const Cover &cover, const Vector<Task> &tasks, const Vector<Made> &made,
  Whole one, Whole past) -> Cover {
  Vector<Dab> dabs;
  for (; one < past; ++one) dabs.push_back({tasks[one].tile, made[one].shade});
  return with(cover, dabs);
}

}  // namespace

void PHOTO::TOOLS::POSE::put(
  Picture &picture, const Vector<Task> &tasks, const Vector<Made> &made) {
  for (Whole one = 0, past = 0; one < tasks.size(); one = past) {
    past = ::alike(tasks, one);
    const Whole layer = tasks[one].layer;
    if (!tasks[one].veil) {
      Tiles &tiles = picture.layers[layer].tiles;
      tiles = ::joined(tiles, tasks, made, one, past);
      continue;
    }
    Selection &held =
      layer == NONE ? picture.selection : picture.layers[layer].mask;
    const Cover under = held ? *held : Cover{picture.size, 0, nullptr};
    held =
      std::make_shared<const Cover>(::joined(under, tasks, made, one, past));
  }
}
