// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include "../bake.hpp"
#include "../session.hpp"
#include "../views.hpp"
#include "../work.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "adjust", TITLE = ".title";
constexpr STRING::Hot TOLD = "adjust <recipe> [<number>...]";
constexpr STRING::Hot LAYERED = "adjust layer <recipe> [<number>...]";
constexpr Whole RECIPE = 1, LAYER = 2;

auto numbers(const Vector<String> &said, Whole from) -> SHEET::Values {
  SHEET::Values values;
  for (Whole place = from; place < said.size(); ++place)
    values.push_back(STRING::number<Float>(said[place]));
  return values;
}

auto adjusts(const Vector<String> &said, Whole place) -> Flag {
  const RECIPE::Row *row =
    said.size() > place ? RECIPE::row(said[place]) : nullptr;
  return row != nullptr && row->use == RECIPE::ADJUST;
}

auto baked(const PICTURE::Picture &picture, PICTURE::Rule rule)
  -> PICTURE::Picture {
  const auto work = BAKE::begin(picture, {.rule = std::move(rule)});
  WORK::CREW::run(BAKE::parts(*work), [&](Whole part) {
    while (!BAKE::turn(*work, part)) {
    }
  });
  return BAKE::done(*work);
}

auto given(const Vector<String> &said, const PICTURE::Picture &picture)
  -> SHEET::Values {
  const RECIPE::Row &row = *RECIPE::row(said[::RECIPE]);
  if (said.size() > ::RECIPE + 1 || row.seed == nullptr)
    return ::numbers(said, ::RECIPE + 1);
  return row.sheet.fields.empty() ? row.seed(RECIPE::counted(picture))
                                  : SHEET::Values{};
}

void adjusted(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (!::adjusts(said, ::RECIPE)) return COMMANDS::refused(session, ::TOLD);
  const Whole front = DOCUMENTS::GET::front();
  const String why = COMMANDS::refusal(front);
  if (!why.empty()) return COMMANDS::refused(session, why);
  const String &name = said[::RECIPE];
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(front);
  const PICTURE::Edit edit = PICTURE::edit(
    PICTURE::LAID, picture,
    ::baked(picture, RECIPE::made(name, ::given(said, picture))),
    name + ::TITLE);
  if (DOCUMENTS::apply(front, edit) != DOCUMENTS::LAID)
    COMMANDS::refused(session, "nothing is changed by it");
}

void layered(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (!::adjusts(said, ::LAYER) || !RECIPE::row(said[::LAYER])->layered)
    return COMMANDS::refused(session, ::LAYERED);
  if (!VIEWS::ADJUST::add(
        DOCUMENTS::GET::front(), said[::LAYER], ::numbers(said, ::LAYER + 1)))
    COMMANDS::refused(session, "no layer can be added");
}

void listed(SHELL::Session &session) {
  for (const RECIPE::Row &row : RECIPE::rows()) {
    if (row.use != RECIPE::ADJUST) continue;
    const SHEET::Values rest = SHEET::rest(row.sheet);
    String line = std::format("{} {}", row.sheet.name, rest.size());
    for (const Float value : rest) line += std::format(" {:g}", value);
    session.print(line);
  }
}

const Flag filed =
  COMMANDS::offer({::NAME, "", ::TOLD, ::adjusted}) &&
  COMMANDS::offer({::NAME, "layer", ::LAYERED, ::layered}) &&
  COMMANDS::offer({::NAME, "recipes", "Lists the adjustments", ::listed});

}  // namespace
