// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.selection.hpp"

#include <algorithm>
#include <memory>
#include <string_view>

#include "../session.hpp"
#include "views.piece.hpp"
#include "views.roster.hpp"
#include "views.selection.alpha.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SELECTION::Picker;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SELECT = TOOLS::SELECT;

SELECT::Join chosen = SELECT::NEW;
SELECTION::Told told;

auto pickers() -> Vector<Picker> & {
  static Vector<Picker> rows;
  return rows;
}

auto held() -> const Picker * {
  const auto at = std::ranges::find(
    ::pickers(), std::string_view(ROSTER::GET::hand().name),
    [](const Picker &one) { return std::string_view(one.tool); });
  return at == ::pickers().end() ? nullptr : &*at;
}

}  // namespace

auto PHOTO::VIEWS::SELECTION::offer(const Picker &picker) -> Flag {
  ::pickers().push_back(picker);
  return true;
}

auto PHOTO::VIEWS::SELECTION::still(const PRESS::Pull &pull) -> Flag {
  const Picker *picker = ::held();
  if (picker == nullptr) return false;
  picker->still(pull);
  return true;
}

auto PHOTO::VIEWS::SELECTION::join(const PRESS::Pull &pull) -> Join {
  if (pull.shift) return pull.alt ? SELECT::INTERSECT : SELECT::ADD;
  return pull.alt ? SELECT::SUBTRACT : ::chosen;
}

void PHOTO::VIEWS::SELECTION::choose(Join join) { ::chosen = join; }

auto PHOTO::VIEWS::SELECTION::vacant(Whole document) -> Flag {
  return DOCUMENTS::GET::stands(document) && PIECE::GET::idle(document) &&
         DOCUMENTS::ready(document);
}

auto PHOTO::VIEWS::SELECTION::take(
  Whole document, const PICTURE::Mask &mask, Join join, const String &act)
  -> Flag {
  return take(document, PICTURE::cover(mask), join, act);
}

auto PHOTO::VIEWS::SELECTION::take(
  Whole document, const PICTURE::Cover &cover, Join join, const String &act)
  -> Flag {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  PICTURE::Picture after = picture;
  PICTURE::Cover made = SELECT::joined(standing(picture), cover, join);
  after.selection = picture.face == PICTURE::QUICK
                      ? std::make_shared<const PICTURE::Cover>(std::move(made))
                      : PICTURE::selection(std::move(made));
  const String said =
    act.empty() && ::held() != nullptr ? ROSTER::GET::act() : act;
  return DOCUMENTS::apply(
           document,
           PICTURE::edit(PICTURE::SELECTED, picture, std::move(after), said)) ==
         DOCUMENTS::LAID;
}

void PHOTO::VIEWS::SELECTION::tell(const Told &told) { ::told = told; }

auto PHOTO::VIEWS::SELECTION::GET::join() -> Join { return ::chosen; }

auto PHOTO::VIEWS::SELECTION::GET::picks() -> Flag {
  return ::held() != nullptr;
}

auto PHOTO::VIEWS::SELECTION::GET::carries() -> Flag {
  return ::held() != nullptr && !::held()->whole;
}

auto PHOTO::VIEWS::SELECTION::GET::told() -> const Told & { return ::told; }
