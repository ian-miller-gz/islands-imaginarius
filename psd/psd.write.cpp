// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "psd.write.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;
using PICTURE::SIDE;

constexpr Whole ROOM = 6, DEPTH = 8, MOST = 56;

auto settled(const PICTURE::Picture &picture) -> PICTURE::Picture {
  if (!picture.piece) return picture;
  PICTURE::PIECE::Work work = PICTURE::PIECE::begin(picture);
  static_cast<void>(PICTURE::PIECE::turn(work, NONE));
  return PICTURE::PIECE::done(work).after;
}

void head(Bytes &out, const Work &work, Flag clear) {
  const auto &[picture, records, slots, bands] = work;
  put(out, SIGN);
  put(out, 1, 2);
  put(out, 0, ::ROOM);
  put(out, std::int64_t(COLOURS + clear + picture.saved.size()), 2);
  put(out, std::int64_t(picture.size.h), 4);
  put(out, std::int64_t(picture.size.w), 4);
  put(out, std::int64_t(::DEPTH), 2);
  put(out, RGB, 2);
  put(out, 0, 4);
}

}  // namespace

auto PHOTO::PSD::begin(const PICTURE::Picture &picture)
  -> std::shared_ptr<Work> {
  const auto work = std::make_shared<Work>();
  work->picture = ::settled(picture);
  constexpr Whole SAVED = ::MOST - COLOURS - 1;
  Vector<PICTURE::Saved> &saved = work->picture.saved;
  std::erase_if(saved, [](const PICTURE::Saved &one) { return !one.mask; });
  if (saved.size() > SAVED) saved.resize(SAVED);
  work->records = records(work->picture);
  for (Whole one = 0; one < work->records.size(); ++one)
    for (Whole id = 0; id < work->records[one].channels.size(); ++id)
      work->slots.emplace_back(one, id);
  work->bands.resize((picture.size.h + SIDE - 1) / SIDE);
  return work;
}

auto PHOTO::PSD::parts(const Work &work) -> Whole {
  return work.slots.size() + work.bands.size();
}

auto PHOTO::PSD::turn(Work &work, Whole part) -> Flag {
  if (part >= work.slots.size()) {
    const Whole number = part - work.slots.size();
    work.bands[number] = band(work, number);
    return true;
  }
  const auto [record, channel] = work.slots[part];
  Channel &made = work.records[record].channels[channel];
  made.bytes = packed(work.records[record], made.id);
  return true;
}

auto PHOTO::PSD::done(Work &work) -> Vector<Byte> {
  const Flag clear = std::ranges::any_of(work.bands, &Band::clear);
  Bytes out;
  ::head(out, work, clear);
  resources(out, work, clear);
  layers(out, work, clear);
  merged(out, work, clear);
  return out;
}

auto PHOTO::PSD::lost(const PICTURE::Picture &picture) -> Flag {
  return std::ranges::any_of(picture.layers, [](const PICTURE::Layer &layer) {
    const Flag ruled = layer.form == PICTURE::FILL ||
                       layer.form == PICTURE::TYPE ||
                       layer.form == PICTURE::SHAPE;
    return (ruled && trade(layer.rule) == nullptr) || !stated(layer);
  });
}

auto PHOTO::PSD::stated(const PICTURE::Layer &layer) -> Flag {
  return layer.form != PICTURE::ADJUSTMENT || trade(layer.rule) != nullptr;
}
