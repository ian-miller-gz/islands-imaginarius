// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "resize.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RESIZE::Made;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "framing", NOTE = "note.resizing";
constexpr Float NEARLY = 0.99f;

struct Asked {
  Whole document = 0;
  RESIZE::Make make;
  std::shared_ptr<Made> made;
};
Asked asked;

auto turned(Made &made, const RESIZE::Make &make) -> Flag {
  const auto counted = [&made](Whole parts, const WORK::Part &part) {
    return WORK::ACTS::share(parts, [&](Whole one) {
      if (!part(one)) return false;
      const Float done = Float(++made.done) / Float(made.parts);
      WORK::ACTS::tell(std::min(done, ::NEARLY));
      return true;
    });
  };
  return make(made, counted);
}

void landed(Whole document, const std::shared_ptr<Made> &made) {
  if (::asked.made != made) return;
  ::asked = {};
  static_cast<void>(DOCUMENTS::apply(document, std::move(made->edit)));
  if (*made->note != '\0') FOOT::note(FOOT::TOLD, made->note);
}

void begun() {
  const Whole document = ::asked.document;
  const auto made = std::make_shared<Made>();
  made->before = DOCUMENTS::GET::picture(document);
  made->levels = SURFACE::GET::levels(document);
  made->edit = {PICTURE::FRAMED, made->before, made->before};
  const Flag taken = WORK::ACTS::ask(
    {document,
     ::NOTE,
     {.turn = [made, make = ::asked.make] { return ::turned(*made, make); },
      .land = [made, document] { ::landed(document, made); },
      .drop =
        [made] {
          if (::asked.made == made) ::asked = {};
        }}});
  if (taken) ::asked.made = made;
}

void stepped() {
  if (::asked.document == 0 || ::asked.made) return;
  if (!DOCUMENTS::GET::stands(::asked.document)) return void(::asked = {});
  if (
    DOCUMENTS::ready(::asked.document) &&
    !WORK::ACTS::GET::busy(::asked.document))
    ::begun();
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::stepped}) &&
  STEPS::offer(
    {.name = ::NAME,
     .rank = STEPS::ACT,
     .escape = FRAMING::withdraw,
     .stands = FRAMING::GET::working,
     .ends = true});

}  // namespace

void PHOTO::VIEWS::RESIZE::begin(Whole document, Make make) {
  if (FRAMING::GET::working() || !DOCUMENTS::GET::stands(document)) return;
  ::asked = {document, std::move(make), nullptr};
}

auto PHOTO::VIEWS::FRAMING::withdraw() -> Flag {
  if (!GET::working()) return false;
  const auto [document, make, made] = std::exchange(::asked, {});
  if (made) static_cast<void>(WORK::ACTS::halt(document));
  return true;
}

auto PHOTO::VIEWS::FRAMING::GET::working() -> Flag {
  return ::asked.document != 0;
}
