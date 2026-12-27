// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <algorithm>

#include "../cartridge.hpp"
#include "../disk.hpp"
#include "../session.hpp"
#include "../work.hpp"
#include "views.fill.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

FILL::Choice chosen;
FILL::Told last;
constexpr Whole FULL = 100;

}  // namespace

auto PHOTO::VIEWS::FILL::asked() -> Map<Whole, Asked> & {
  static Map<Whole, Asked> rows;
  return rows;
}

void PHOTO::VIEWS::FILL::choose(const Choice &choice) {
  ::chosen = choice;
  ::chosen.where.tolerance =
    std::min(choice.where.tolerance, TOOLS::FILL::MOST);
  ::chosen.way.opacity = std::clamp<Whole>(choice.way.opacity, 1, ::FULL);
}

void PHOTO::VIEWS::FILL::press(
  Whole document, PICTURE::Cell at, const Choice &choice) {
  tell({});
  if (PICTURE::seat(DOCUMENTS::GET::picture(document).size, at) == NONE) return;
  const All all{.colour = SESSION::COLOURS::GET::first(), .way = choice.way};
  asked().insert_or_assign(
    document, Asked{
                .at = at,
                .where = choice.where,
                .all = all,
                .work = nullptr,
                .since = DISK::GET::clock()});
}

void PHOTO::VIEWS::FILL::lay(Whole document, const All &all) {
  if (!DOCUMENTS::GET::stands(document) || GET::working(document)) return;
  tell({});
  asked().emplace(
    document,
    Asked{
      .whole = true, .all = all, .work = nullptr, .since = DISK::GET::clock()});
}

auto PHOTO::VIEWS::FILL::withdraw() -> Flag {
  const Whole document = DOCUMENTS::GET::front();
  const auto found = asked().extract(document);
  if (found.empty()) return false;
  if (found.mapped().work) static_cast<void>(WORK::ACTS::halt(document));
  return true;
}

void PHOTO::VIEWS::FILL::tell(const Told &told) { ::last = told; }

auto PHOTO::VIEWS::FILL::GET::choice() -> const Choice & { return ::chosen; }

auto PHOTO::VIEWS::FILL::GET::working(Whole document) -> Flag {
  return asked().contains(document);
}

auto PHOTO::VIEWS::FILL::GET::told() -> const Told & { return ::last; }
