// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.fill.hpp"

#include <algorithm>
#include <numeric>
#include <utility>

#include "../composite.hpp"

using namespace PHOTO::PICTURE;

namespace {
using namespace PHOTO;

auto reader(const Picture &picture, Flag shown) -> SEARCH::Reader {
  if (shown || picture.face == BODY)
    return COMPOSITE::reader(picture, shown);
  return [picture](Whole tile) { return target(picture, tile); };
}

auto wall(const Picture &picture) -> Selection {
  return picture.face == QUICK ? nullptr : picture.selection;
}

}  // namespace

auto PHOTO::TOOLS::FILL::begin(
  const Picture &picture, Cell at, const Choice &choice, const Paint &paint)
  -> Work {
  Work work;
  work.picture = work.before = picture;
  work.paint = paint;
  work.reader = ::reader(picture, choice.shown);
  work.tolerance = choice.tolerance;
  work.smooth = choice.smooth;
  work.search = SEARCH::begin(
    picture.size, work.reader, at,
    {choice.tolerance, choice.every, choice.corners}, ::wall(picture));
  return work;
}

auto PHOTO::TOOLS::FILL::begin(
  const Picture &picture, const Paint &paint, Flag keep) -> Work {
  Work work;
  work.picture = work.before = picture;
  work.paint = paint;
  if (keep)
    for (Layer &layer : work.picture.layers)
      if (layer.number == picture.aimed) layer.facts.clear = true;
  work.due.resize(tiles(picture.size));
  std::iota(work.due.begin(), work.due.end(), Whole{0});
  if (const Selection selection = ::wall(picture); selection)
    std::erase_if(work.due, [&](Whole tile) {
      return !shade(*selection, tile);
    });
  work.laid = picture.size.w * picture.size.h;
  work.found = true;
  return work;
}

auto PHOTO::TOOLS::FILL::done(Work &work, const String &act) -> Edit {
  Picture after = put(work.before, work.patches);
  work.patches.clear();
  return edit(LAID, work.before, std::move(after), act);
}
