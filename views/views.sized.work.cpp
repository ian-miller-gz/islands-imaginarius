// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../resample.hpp"
#include "../session.hpp"
#include "../tools.hpp"
#include "../work.hpp"
#include "raised/raised.hpp"
#include "views.sized.internal.hpp"

namespace {

using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FRAME = PICTURE::FRAME;
using Made = std::shared_ptr<FRAME::Work>;
using SIZED::asked;

constexpr STRING::Hot NOTE = "note.resizing";
constexpr Whole TILES = 64;

void landed(Whole document, const Made &work) {
  const DOCUMENTS::Answer answer =
    DOCUMENTS::apply(document, FRAME::done(*work));
  if (asked().work != work) return;
  asked().work = nullptr;
  if (answer == DOCUMENTS::LAID || answer == DOCUMENTS::SAME) SIZED::lower();
}

auto turned(FRAME::Work &work) -> Flag {
  WORK::ACTS::tell(Float(work.layer) / Float(work.before.layers.size()));
  if (!FRAME::turn(work, ::TILES)) return false;
  const PICTURE::Matrix lie =
    RESAMPLE::shift({-double(work.frame.x), -double(work.frame.y)});
  static_cast<void>(TOOLS::VECTOR::follow(work.edit, lie, WORK::ACTS::share));
  return true;
}

void dropped(const Made &work) {
  if (asked().work == work) asked() = {};
}

}  // namespace

void PHOTO::VIEWS::SIZED::begin() {
  const Whole document = asked().document;
  const auto work = std::make_shared<FRAME::Work>(
    FRAME::begin(DOCUMENTS::GET::picture(document), asked().frame));
  const Flag taken = WORK::ACTS::ask(
    {document,
     ::NOTE,
     {.turn = [work] { return ::turned(*work); },
      .land = [work, document] { ::landed(document, work); },
      .drop = [work] { ::dropped(work); }}});
  if (taken) asked().work = work;
}

void PHOTO::VIEWS::SIZED::lower() {
  asked() = {};
  if (std::string_view(RAISED::GET::standing()) == NAME) RAISED::lower();
}
