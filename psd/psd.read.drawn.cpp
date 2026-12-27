// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <atomic>
#include <utility>

#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;
using PICTURE::Window;

constexpr Whole LANES = 4;

auto empty(const Window &window) -> Flag {
  return window.from.y == window.to.y;
}

struct Asked {
  const Lane *lane = nullptr;
  Window room, seen;
  Plane *plane = nullptr;
};

auto placed(const File &file, Integer id) -> Whole {
  if (id == ALPHA) return COLOURS;
  const Integer colours = file.mode == GREY ? 1 : Integer(COLOURS);
  return id >= 0 && id < colours ? Whole(id) : LANES;
}

auto asked(
  const File &file, const Entry &entry, PICTURE::Size size,
  std::array<Plane, LANES> &planes, Plane &veil) -> Vector<Asked> {
  const Window own = seen(entry.room, size);
  const Window its = seen(entry.veil, size);
  Vector<Asked> all;
  for (const Lane &lane : entry.lanes) {
    const Whole place = ::placed(file, lane.id);
    if (place < LANES && !::empty(own))
      all.push_back({&lane, entry.room, own, &planes[place]});
    if (lane.id == VEIL && entry.veiled && !::empty(its))
      all.push_back({&lane, entry.veil, its, &veil});
  }
  return all;
}

auto filled(
  const File &file, const Entry &entry, PICTURE::Size size, const Share &share,
  PICTURE::Layer &layer) -> Flag {
  std::array<Plane, LANES> planes;
  Plane veil;
  const Vector<Asked> all = ::asked(file, entry, size, planes, veil);
  std::atomic<Flag> good{true};
  const Flag read = share(all.size(), [&](Whole at) {
    const auto &[lane, room, seen, plane] = all[at];
    if (!unpacked(packed(lane->data, room, file.depth), seen, *plane))
      good = false;
    return true;
  });
  if (!read || !good) return false;
  const Window own = seen(entry.room, size);
  layer.tiles = {size, nullptr};
  if (layer.form == PICTURE::PIXEL && !::empty(own) && !planes[0].empty())
    layer.tiles = tiled(size, own, planes, share);
  if (!entry.veiled) return true;
  for (PICTURE::Channel &one : veil)
    if (entry.turned) one = PALETTE::WHOLE - one;
  const PICTURE::Channel rest =
    entry.turned ? PALETTE::WHOLE - entry.rest : entry.rest;
  layer.mask = std::make_shared<const PICTURE::Cover>(
    shaded(size, seen(entry.veil, size), veil, rest));
  return true;
}

auto shifted(const Window &window, PICTURE::Cell by) -> Window {
  return {
    {window.from.x - by.x, window.from.y - by.y},
    {window.to.x - by.x, window.to.y - by.y}};
}

}  // namespace

auto PHOTO::PSD::drawn(
  const File &file, const Entry &entry, const Share &share,
  PICTURE::Layer &layer) -> Flag {
  const Window all = PSD::kept(entry, file.size);
  const PICTURE::Size size{
    Whole(all.to.x - all.from.x), Whole(all.to.y - all.from.y)};
  Entry moved = entry;
  moved.room = ::shifted(entry.room, all.from);
  moved.veil = ::shifted(entry.veil, all.from);
  if (!::filled(file, moved, size, share, layer)) return false;
  layer = PICTURE::BEYOND::narrow(std::move(layer), all, file.size);
  return true;
}
