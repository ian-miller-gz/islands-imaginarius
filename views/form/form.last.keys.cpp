// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"
#include "form.hpp"
#include "form.last.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot ACT = "Last filter";
constexpr Whole FIRST = 10;

auto able() -> Flag {
  return !FORM::GET::last().name.empty() &&
         SESSION::DOCUMENTS::GET::front() != 0;
}

auto keyed() -> Flag {
  if (::able()) FORM::repeat();
  return ::able();
}

const Flag filed = MENU::offer(
                     MENU::Row{
                       .menu = "filter",
                       .id = "filter.last",
                       .rank = ::FIRST,
                       .act = FORM::repeat,
                       .able = ::able,
                       .key = ::ACT}) &&
                   HEARING::offer(
                     HEARING::Act{
                       {.area = "Image",
                        .act = ::ACT,
                        .chord = {.code = 'F', .control = true, .alt = true}},
                       ::keyed,
                       true});

}  // namespace
