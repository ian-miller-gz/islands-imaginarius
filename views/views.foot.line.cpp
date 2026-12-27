// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include "../session.hpp"
#include "../text.hpp"
#include "views.foot.hpp"
#include "views.form.hpp"
#include "views.frame.hpp"
#include "views.picked.hpp"
#include "views.roster.hpp"
#include "views.source.hpp"
#include "views.transform.hpp"
#include "views.typing.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot MASKED = "note.mask", QUICK = "note.quick";
constexpr STRING::Hot WRITING = "type.writing.line", SOURCE = "note.source";
constexpr STRING::Hot MOVED = "note.mask.moved", EVEN = "transform.even.line";

auto faced() -> PICTURE::Face {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  return front == 0 ? PICTURE::BODY
                    : SESSION::DOCUMENTS::GET::picture(front).face;
}

auto paints(const ROSTER::Tool &tool) -> Flag {
  const std::string_view name = tool.name;
  return tool.tipped || name == "gradient" || name == "bucket";
}

auto named() -> String {
  if (*PICKED::GET::asked() != '\0') return PICKED::GET::line();
  if (FORM::GET::picks()) return std::format("{}.line", FORM::GET::standing());
  const std::string_view hand = ROSTER::GET::hand().name;
  const std::string_view act = ROSTER::GET::options().name;
  if (act == "transform" && TRANSFORM::GET::even()) return ::EVEN;
  if (act != hand) return std::format("{}.line", act);
  if (TYPING::GET::document() != 0) return ::WRITING;
  if (hand == "stamp" || hand == "heal")
    if (SOURCE::GET::chosen().document == 0) return ::SOURCE;
  if (::faced() == PICTURE::QUICK) return ::QUICK;
  if (::faced() == PICTURE::MASK && hand == "move") return ::MOVED;
  if (::faced() == PICTURE::MASK && ::paints(ROSTER::GET::hand()))
    return ::MASKED;
  return std::format("tool.{}.line", hand);
}

void turned() {
  static String last;
  static Whole generation = 0;
  const Whole now = PHOTO::TEXT::GET::generation();
  const String id = ::named();
  if (last == id && generation == now) return;
  last = id;
  generation = now;
  if (PHOTO::TEXT::stated(id))
    FOOT::note(FOOT::LINE, id);
  else
    FOOT::lower(FOOT::LINE);
}

const Flag filed =
  VIEWS::offer(Turn{.name = "foot.line", .stage = TURN, .turn = ::turned});

}  // namespace
