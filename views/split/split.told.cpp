// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "../views.hearing.hpp"
#include "../views.text.hpp"
#include "split.internal.hpp"

namespace {
using namespace PHOTO;

constexpr STRING::Hot AREA = "View", TOOLTIP = ".tooltip";

}  // namespace

auto PHOTO::VIEWS::SPLIT::told(const View &view) -> String {
  const String id = String(view.title) + ::TOOLTIP;
  if (!PHOTO::TEXT::stated(id)) return {};
  return VIEWS::TEXT::told(
    id, VIEWS::HEARING::spelled(::AREA, PHOTO::TEXT::get(view.title)));
}
