// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../palette.hpp"
#include "psd.read.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Float LAID = 0.9f;

auto plain(const File &file) -> Flag {
  return file.mode == RGB || file.mode == GREY;
}

auto layered(
  const File &file, const Entries &entries, const Notes &notes,
  const Share &share, const Tell &tell, Read &read) -> Flag {
  Grown grown = PSD::grown(entries.all);
  const Whole all = grown.layers.size();
  if (all == 0 || all > PICTURE::LAYERS) return false;
  for (Whole at = 0; at < all; ++at) {
    const Entry &entry = entries.all[grown.from[at]];
    PICTURE::Layer &layer = grown.layers[at];
    if (!drawn(file, entry, share, layer)) return false;
    if (layer.form == PICTURE::FILL)
      layer.tiles =
        PICTURE::filled(file.size, RECIPE::FILLS::colour(*layer.rule));
    grown.lost = grown.lost || passed(entry, file.size);
    if (tell) tell(::LAID * Float(at + 1) / Float(all));
  }
  PICTURE::Picture &picture = read.picture;
  picture.layers = std::move(grown.layers);
  picture.next = grown.next;
  picture.aimed = picture.layers.back().number;
  for (Whole at = 0; at < all; ++at)
    if (grown.from[at] == notes.aimed)
      picture.aimed = picture.layers[at].number;
  read.lost = grown.lost;
  return true;
}

}  // namespace

auto PHOTO::PSD::owns(const Vector<Byte> &first) -> Flag {
  return std::string_view(first.data(), first.size()).starts_with(SIGN);
}

auto PHOTO::PSD::read(const Bytes &bytes, const Share &share, const Tell &tell)
  -> Read {
  const File file = opened(bytes);
  Read read{.picture = {}, .fault = file.fault};
  if (file.fault != GOOD) return read;
  const Notes notes = PSD::notes(file.resources);
  read.picture = PICTURE::create(file.size);
  read.picture.palette = PALETTE::ramps();
  read.picture.dots = notes.dots;
  read.picture.guides = notes.guides;
  const Entries entries = PSD::entries(file);
  const Flag stood = entries.good && ::plain(file) &&
                     ::layered(file, entries, notes, share, tell, read);
  if (!stood && !flat(file, entries.clear, share, read)) {
    read.fault = ::plain(file) ? TORN : STRANGE;
    return read;
  }
  if (!stood) read.lost = !entries.all.empty() || !::plain(file);
  saved(file, notes, entries.clear, read);
  if (tell) tell(1.0f);
  return read;
}
