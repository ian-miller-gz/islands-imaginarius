// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <memory>

#include "../../session.hpp"
#include "../../views.hpp"
#include "../../work.hpp"
#include "form.faded.hpp"
#include "form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using COMPOSITE::Levels;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "fade", NOTE = "note.applying";
constexpr Whole RANK = 30;

std::shared_ptr<const Levels> under;

auto sheet() -> const SHEET::Sheet & {
  static const SHEET::Sheet one{
    .name = ::NAME,
    .title = "fade.title",
    .fields = {
      {.id = "opacity", .resting = 100},
      {.id = "mode", .kind = SHEET::CHOICE, .words = VALUES::modes()}}};
  return one;
}

auto faded() -> const PICTURE::Edit * {
  const DOCUMENTS::Document &front =
    DOCUMENTS::GET::document(DOCUMENTS::GET::front());
  return front.document == 0 ? nullptr
                             : FORM::fadable(front.history, front.picture);
}

auto job(Whole document, const PICTURE::Picture &before) -> WORK::Job {
  const auto levels = std::make_shared<Levels>(SURFACE::GET::levels(document));
  return {
    .turn =
      [levels, before] {
        COMPOSITE::follow(
          *levels, before, COMPOSITE::HALVES, WORK::ACTS::share);
        return COMPOSITE::owed(*levels, before, COMPOSITE::HALVES) == 0;
      },
    .land = [levels] { ::under = levels; },
    .drop =
      [] {
        if (String(FORM::GET::standing()) == ::NAME) RAISED::lower(FORM::NAME);
      }};
}

auto opened() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  const PICTURE::Edit *last = ::faded();
  if (last == nullptr || !DOCUMENTS::free(front)) return false;
  FORM::kept().erase(::NAME);
  ::under = nullptr;
  return WORK::ACTS::ask({front, ::NOTE, ::job(front, last->before)});
}

void tried(const SHEET::Values &values) {
  constexpr Float WHOLE = Float(PHOTO::PALETTE::WHOLE) / 100.0f;
  const Float opacity = SHEET::told(::sheet(), values, "opacity");
  TRIAL::show(
    BAKE::Want{
      .blend = PICTURE::Blend(Whole(SHEET::told(::sheet(), values, "mode"))),
      .opacity = PICTURE::Channel(std::llround(opacity * WHOLE)),
      .under = ::under});
}

const Flag filed = FORM::offer(
  FORM::Form{
    .sheet = ::sheet(),
    .use = FORM::EDIT,
    .menu = "edit",
    .rank = ::RANK,
    .key = "Fade",
    .able = [] { return ::faded() != nullptr; },
    .open = ::opened,
    .tried = ::tried,
    .land =
      [](const SHEET::Values &) { TRIAL::land(PICTURE::LAID, FORM::FADED); }});

}  // namespace
