// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../../tools.hpp"
#include "resize.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RESIZE::Made;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FRAME = PICTURE::FRAME;
namespace FRAMES = RESAMPLE::FRAMES;

constexpr STRING::Hot LARGE = "note.over", PIXELS = "note.pixels";
constexpr STRING::Hot EVEN = "note.trim";
constexpr Whole TILES = 64;

auto refused(PICTURE::Size size) -> Flag {
  if (PICTURE::fits(size)) return false;
  FOOT::note(FOOT::TOLD, ::LARGE);
  return true;
}

auto laid(
  Made &made, const FRAMES::Want &want, const String &act,
  const WORK::Share &share) -> Flag {
  made.parts = FRAMES::parts(made.before, want) + 1;
  made.edit = FRAMES::framed(made.before, made.levels, want, act, share);
  if (TOOLS::VECTOR::follow(made.edit, want.lie, share) > 0)
    made.note = ::PIXELS;
  return true;
}

struct Cut {
  std::optional<FRAME::Frame> frame;
  String act;
  std::optional<FRAME::Work> work;
};

auto cut(Cut &cut, Made &made, const WORK::Share &share) -> Flag {
  if (!cut.work && !cut.frame) {
    FRAME::Frame rim;
    const auto shown = [&made](Whole tile) {
      return COMPOSITE::tile(made.before, tile);
    };
    if (!FRAME::rim(made.before, shown, rim)) {
      made.note = ::EVEN;
      return true;
    }
    cut.frame = rim;
  }
  if (!cut.work) cut.work = FRAME::begin(made.before, *cut.frame);
  if (!FRAME::turn(*cut.work, ::TILES)) return false;
  made.edit = FRAME::done(*cut.work);
  made.edit.act = cut.act;
  const auto &[x, y, w, h] = *cut.frame;
  static_cast<void>(TOOLS::VECTOR::follow(
    made.edit, RESAMPLE::shift({-double(x), -double(y)}), share));
  return true;
}

void begin(Whole document, std::optional<FRAME::Frame> frame, String act) {
  const auto held = std::make_shared<Cut>(Cut{frame, std::move(act), {}});
  RESIZE::begin(document, [held](Made &made, const WORK::Share &share) {
    return ::cut(*held, made, share);
  });
}

}  // namespace

void PHOTO::VIEWS::FRAMING::ask(
  Whole document, const FRAMES::Want &want, const String &act) {
  if (::refused(want.size)) return;
  RESIZE::begin(document, [want, act](Made &made, const WORK::Share &share) {
    return ::laid(made, want, act, share);
  });
}

void PHOTO::VIEWS::FRAMING::ask(
  Whole document, const FRAME::Frame &frame, const String &act) {
  if (!::refused({frame.w, frame.h})) ::begin(document, frame, act);
}

void PHOTO::VIEWS::FRAMING::trim(Whole document) {
  ::begin(document, {}, "act.trim");
}

void PHOTO::VIEWS::FRAMING::dots(Whole document, Float dots) {
  const PICTURE::Picture &before = DOCUMENTS::GET::picture(document);
  PICTURE::Picture after = before;
  after.dots = dots;
  static_cast<void>(DOCUMENTS::apply(
    document,
    PICTURE::edit(PICTURE::NOTED, before, std::move(after), "act.size")));
}
