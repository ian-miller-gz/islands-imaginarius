// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"
#include "form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "fade";

auto keyed() -> Flag {
  const FORM::Form *form = FORM::found(::NAME);
  if (form == nullptr || !form->able()) return false;
  FORM::raise(::NAME);
  return true;
}

const Flag filed = HEARING::offer(
  HEARING::Act{
    {.area = "Edit",
     .act = "Fade",
     .chord = {.code = Whole('F'), .control = true, .shift = true}},
    ::keyed,
    true});

}  // namespace
