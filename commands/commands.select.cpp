// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using COMMANDS::Row;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "select";
constexpr STRING::Hot USE = "select all | none | last | rest";

template <void (*ACT)(Whole)>
void acted(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture");
  if (!SELECTION::vacant(front))
    return COMMANDS::refused(session, "the picture is not free");
  ACT(front);
}

void used(SHELL::Session &session) { COMMANDS::refused(session, ::USE); }

const Row ROWS[] = {
  {::NAME, "", ::USE, ::used},
  {::NAME, "all", "Selects every pixel", ::acted<SELECTION::all>},
  {::NAME, "none", "Selects nothing", ::acted<SELECTION::none>},
  {::NAME, "last", "Selects the last area again", ::acted<SELECTION::last>},
  {::NAME, "rest", "Selects the inverse", ::acted<SELECTION::rest>}};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const Row &row) { return COMMANDS::offer(row); });

}  // namespace
