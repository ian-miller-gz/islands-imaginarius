// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "../views.quick.hpp"
#include "file.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace KEPT = SESSION::FILING;

auto titled(Whole document) -> String {
  String name = KEPT::GET::name(document);
  if (QUICK::GET::standing(document))
    name = PHOTO::TEXT::fill("tab.quick", {name});
  if (!KEPT::GET::unsaved(document)) return name;
  return PHOTO::TEXT::fill("tab.unsaved", {name});
}

const Flag filed = [] {
  REGIONS::named(::titled);
  REGIONS::crossed(LEAVING::close);
  LEAVING::hold(FILING::save);
  return VIEWS::offer(
    Turn{.name = "file.tab", .stage = HEAD, .turn = FILES::called});
}();

}  // namespace
