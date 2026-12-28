// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../work.hpp"
#include "session.documents.hpp"
#include "session.place.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using namespace PHOTO::SESSION::PLACE;
using Held = std::shared_ptr<Work>;

struct Standing {
  Whole working = 0;
  Vector<Held> read;
  Vector<Placed> landed;
};
Standing all;

void begin(const Held &work) {
  work->canvas = DOCUMENTS::GET::picture(work->document).size;
  WORK::SAVES::ask(
    {.turn = [work] { return PLACE::turn(*work); },
     .land = [work] { ::all.read.push_back(work); },
     .drop = nullptr,
     .spare = true});
}

void again(const Held &work) {
  work->next = 0;
  work->images.clear();
  work->answer = FILING::DONE;
  ::begin(work);
}

void ended(const Placed &placed) {
  --::all.working;
  ::all.landed.push_back(placed);
}

auto laid(const Held &work, auto (*idle)(Whole)->Flag) -> Flag {
  const Whole document = work->document;
  if (!DOCUMENTS::GET::stands(document)) return ::ended({}), true;
  if (!idle(document) || !DOCUMENTS::ready(document)) return false;
  const PICTURE::Picture picture = DOCUMENTS::GET::picture(document);
  if (!(picture.size == work->canvas)) return ::again(work), true;
  const auto answer =
    DOCUMENTS::apply(document, PLACE::edited(picture, work->images));
  if (answer == DOCUMENTS::WAIT) return false;
  const Whole count = DOCUMENTS::GET::picture(document).layers.size();
  const Whole layers = count - picture.layers.size();
  ::ended({document, layers, work->answer, layers < work->images.size()});
  return true;
}

}  // namespace

void PHOTO::SESSION::PLACE::ask(
  Whole document, const Vector<String> &paths, PICTURE::Cell middle) {
  if (paths.empty() || !DOCUMENTS::GET::stands(document)) return;
  ++::all.working;
  ::begin(
    std::make_shared<Work>(
      Work{.document = document, .paths = paths, .middle = middle}));
}

void PHOTO::SESSION::PLACE::turn(auto (*idle)(Whole document)->Flag) {
  ::all.landed.clear();
  Vector<Held> left;
  for (const Held &work : std::exchange(::all.read, {}))
    if (!::laid(work, idle)) left.push_back(work);
  ::all.read.insert(::all.read.begin(), left.begin(), left.end());
}

auto PHOTO::SESSION::PLACE::GET::landed() -> const Vector<Placed> & {
  return ::all.landed;
}

auto PHOTO::SESSION::PLACE::GET::working() -> Whole { return ::all.working; }

auto PHOTO::SESSION::PLACE::GET::waiting() -> Flag {
  return !::all.read.empty();
}
