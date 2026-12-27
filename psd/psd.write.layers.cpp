// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../composite.hpp"
#include "psd.write.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole NUMBER = 4, SHORT = 2;

void window(Bytes &out, const Record &record, const PICTURE::Window &window) {
  const auto &[x, y] = record.from;
  for (const Integer side :
       {window.from.y + y, window.from.x + x, window.to.y + y, window.to.x + x})
    put(out, side, ::NUMBER);
}

void veil(Bytes &out, const Record &record) {
  const Whole at = out.size();
  put(out, 0, ::NUMBER);
  if (record.channels.back().id != VEIL) return;
  ::window(out, record, record.veil);
  put(out, record.wide.mask->rest, 1);
  const Flag thin = record.facts.density != PALETTE::WHOLE;
  put(out, (record.facts.masked ? 0 : IDLE) | (thin ? THINNED : 0), 1);
  put(out, thin ? 1 : 0, 1);
  put(out, thin ? record.facts.density : 0, 1);
  length(out, at);
}

auto marked(const Record &record) -> Whole {
  const Flag bare = record.box.from.y == record.box.to.y;
  return KNOWN | (record.facts.clear ? KEPT : 0) |
         (record.facts.shown ? 0 : HIDDEN) | (bare ? BARE : 0);
}

void told(Bytes &out, const Record &record) {
  ::window(out, record, record.box);
  put(out, std::int64_t(record.channels.size()), ::SHORT);
  for (const Channel &one : record.channels) {
    put(out, one.id, ::SHORT);
    put(out, std::int64_t(one.bytes.size()), ::NUMBER);
  }
  put(out, MARK);
  put(out, COMPOSITE::modes()[record.facts.blend].key);
  put(out, record.facts.opacity, 1);
  put(out, record.facts.clipped ? 1 : 0, 1);
  put(out, std::int64_t(::marked(record)), 1);
  put(out, 0, 1);
  const Whole at = out.size();
  put(out, 0, ::NUMBER);
  ::veil(out, record);
  put(out, 0, ::NUMBER);
  counted(out, record.facts.name, ::NUMBER);
  for (const Block &block : record.blocks) put(out, block);
  length(out, at);
}

}  // namespace

void PHOTO::PSD::put(Bytes &out, const Block &block) {
  put(out, MARK);
  put(out, block.key);
  const Whole at = out.size();
  put(out, 0, ::NUMBER);
  put(out, block.body);
  fill(out, at, ::NUMBER);
  length(out, at);
}

void PHOTO::PSD::layers(Bytes &out, const Work &work, Flag clear) {
  const Whole all = out.size();
  put(out, 0, ::NUMBER);
  const Whole at = out.size();
  put(out, 0, ::NUMBER);
  const auto count = std::int64_t(work.records.size());
  put(out, clear ? -count : count, ::SHORT);
  for (const Record &one : work.records) ::told(out, one);
  for (const Record &one : work.records)
    for (const Channel &channel : one.channels) put(out, channel.bytes);
  fill(out, at, ::NUMBER);
  length(out, at);
  put(out, 0, ::NUMBER);
  length(out, all);
}
