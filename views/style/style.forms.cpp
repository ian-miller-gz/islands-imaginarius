// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../recipe.hpp"
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Layer;
using PICTURE::Picture;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace STACK = PICTURE::STACK;

constexpr STRING::Hot REFUSED = "note.style", OVERLAY = "style.overlay";

auto front() -> const Picture & {
  return DOCUMENTS::GET::picture(DOCUMENTS::GET::front());
}

auto aimed(const Picture &picture) -> const Layer & {
  return PICTURE::layer(picture, picture.aimed);
}

auto opened() -> Flag {
  if (STYLE::GET::able(::aimed(::front()))) return true;
  FOOT::note(FOOT::TOLD, ::REFUSED);
  return false;
}

auto begun(const SHEET::Sheet &sheet, Flag fresh) -> SHEET::Values {
  const Picture &picture = ::front();
  const PICTURE::Rule had =
    RECIPE::STYLE::found(::aimed(picture).effects, sheet.name);
  if (had && !fresh) return had->values;
  SHEET::Values values = RECIPE::STYLE::rested(sheet, picture.size);
  if (String(sheet.name) != ::OVERLAY) return values;
  const PHOTO::PALETTE::Colour ink = SESSION::COLOURS::GET::first();
  const Whole at = SHEET::find(sheet, "colour");
  const Whole place = SHEET::place(sheet, at, 0, values);
  values[place] = Float(ink.red);
  values[place + 1] = Float(ink.green);
  values[place + 2] = Float(ink.blue);
  return values;
}

void tried(const SHEET::Values &values) {
  const Picture &before = TRIAL::GET::before();
  auto effects = RECIPE::STYLE::put(
    ::aimed(before).effects, RECIPE::made(FORM::GET::standing(), values));
  TRIAL::show(STACK::styled(before, before.aimed, std::move(effects)).after);
}

void landed(const SHEET::Values &) {
  TRIAL::land(
    PICTURE::STACKED, RECIPE::row(FORM::GET::standing())->sheet.title);
}

const Flag filed = VIEWS::offer(
  Turn{.name = "style.forms", .stage = HEAD, .turn = [] {
         static Flag done = false;
         if (std::exchange(done, true)) return;
         for (const RECIPE::STYLE::Row &row : RECIPE::STYLE::rows())
           static_cast<void>(FORM::offer(
             FORM::Form{
               .sheet = RECIPE::row(row.name)->sheet,
               .open = ::opened,
               .begins = ::begun,
               .tried = ::tried,
               .land = ::landed}));
       }});

}  // namespace

auto PHOTO::VIEWS::STYLE::GET::able(const Layer &layer) -> Flag {
  return layer.form != PICTURE::GROUP && layer.form != PICTURE::ADJUSTMENT;
}

void PHOTO::VIEWS::STYLE::raise(
  const String &effect, const RAISED::Control &at) {
  FORM::raise(effect, at);
}
