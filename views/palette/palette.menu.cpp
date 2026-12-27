// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/input.hpp>

#include "palette.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole FETCH = 10, SEND = 20, COPY = 100, PASTE = 110, RESET = 200;

void reset() {
  static_cast<void>(VIEWS::PALETTE::take(
    DOCUMENTS::GET::front(),
    {VIEWS::PALETTE::shown().name, PHOTO::PALETTE::ramps().swatches}));
}

void copied() {
  INPUT::CLIPBOARD::write(
    PHOTO::PALETTE::HEX::written(VIEWS::PALETTE::shown()));
}

void pasted() {
  VIEWS::PALETTE::paste(DOCUMENTS::GET::front(), INPUT::CLIPBOARD::read());
}

auto filled() -> Flag { return !VIEWS::PALETTE::shown().swatches.empty(); }

auto row(
  STRING::Hot id, Whole rank, void (*act)(), auto (*able)()->Flag = nullptr)
  -> MENU::Row {
  return {
    .menu = VIEWS::PALETTE::PAGE,
    .id = id,
    .rank = rank,
    .act = act,
    .able = able};
}

const MENU::Row ROWS[] = {
  ::row("swatches.import", ::FETCH, VIEWS::PALETTE::fetch),
  ::row("swatches.export", ::SEND, VIEWS::PALETTE::send, ::filled),
  ::row("swatches.copy", ::COPY, ::copied, ::filled),
  ::row("swatches.paste", ::PASTE, ::pasted),
  ::row("swatches.reset", ::RESET, ::reset)};

const Flag filed = std::ranges::all_of(
  ::ROWS, [](const MENU::Row &row) { return MENU::offer(row); });

}  // namespace
