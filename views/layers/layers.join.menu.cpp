// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../composite.hpp"
#include "../../session.hpp"
#include "../../text.hpp"
#include "layers.copies.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace JOINING = COMPOSITE::JOIN;
using Asked = auto (*)(const PICTURE::Picture &) -> JOINING::Answer;

constexpr STRING::Hot LAYER = "layer", DOWN = "act.merge.down";
constexpr Whole MERGED = 700, SEEN = 710, STAMPED = 720, FLAT = 730;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

template <void (*ACT)(Whole)>
void acted() {
  if (::front() != 0) ACT(::front());
}

template <Asked ASKED>
auto able() -> Flag {
  return ::front() != 0 && PIECE::GET::idle(::front()) &&
         ASKED(DOCUMENTS::GET::picture(::front())).refusal != JOINING::NOTHING;
}

auto merges() -> Vector<MENU::Item> {
  const STRING::Hot act =
    ::front() == 0 ? ::DOWN
                   : JOINING::merged(DOCUMENTS::GET::picture(::front())).act;
  return {
    {.text = PHOTO::TEXT::get(act),
     .key = HEARING::spelled("", LAYERS::MERGE),
     .able = ::able<JOINING::merged>()}};
}

void merged(Whole) { ::acted<LAYERS::merge>(); }

const MENU::Run RUNS[] = {
  {LAYERS::ROW, ::MERGED, ::merges, ::merged},
  {::LAYER, ::MERGED, ::merges, ::merged}};

const MENU::Row SEEING = {
  .menu = ::LAYER,
  .id = "act.merge.visible",
  .rank = ::SEEN,
  .act = ::acted<LAYERS::visible>,
  .able = ::able<JOINING::visible>,
  .key = LAYERS::VISIBLE};
const MENU::Row STAMPING = {
  .menu = ::LAYER,
  .id = "act.merge.stamp",
  .rank = ::STAMPED,
  .act = ::acted<LAYERS::stamp>,
  .able = ::able<JOINING::stamped>,
  .key = LAYERS::STAMPS};
const MENU::Row FLATTENING = {
  .menu = ::LAYER,
  .id = "act.merge.flat",
  .rank = ::FLAT,
  .act = ::acted<LAYERS::flatten>,
  .able = ::able<JOINING::flat>};

auto offered(MENU::Row row) -> Flag {
  row.menu = LAYERS::ROW;
  return MENU::offer(row);
}

const Flag filed =
  std::ranges::all_of(
    ::RUNS, [](const MENU::Run &run) { return MENU::offer(run); }) &&
  MENU::offer(::SEEING) && MENU::offer(::STAMPING) &&
  MENU::offer(::FLATTENING) && ::offered(::SEEING) && ::offered(::FLATTENING);

}  // namespace
