// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "journal.fine.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

enum Way { EVEN, ROWED, FORETOLD };

auto rowed(const Cells &cells) -> JOURNAL::Bytes {
  JOURNAL::Bytes bytes(cells.size()), packed;
  for (Whole at = 0; at < cells.size(); ++at)
    bytes[at] = Byte(cells[at] - (at < SIDE ? 0 : cells[at - SIDE]));
  JOURNAL::runs(packed, bytes.data(), bytes.size());
  return packed;
}

void rowed(JOURNAL::BYTES::Body &body, Cells &cells) {
  JOURNAL::Bytes bytes(cells.size());
  JOURNAL::runs(body, bytes.data(), bytes.size());
  for (Whole at = 0; at < cells.size(); ++at)
    cells[at] =
      Channel(Channel(bytes[at]) + (at < SIDE ? 0 : cells[at - SIDE]));
}

}  // namespace

void PHOTO::JOURNAL::shade(Bytes &out, const Cells &cells) {
  const Flag even = std::ranges::all_of(
    cells, [&cells](Channel one) { return one == cells.front(); });
  if (even) {
    BYTES::whole(out, ::EVEN);
    return BYTES::whole(out, cells.front());
  }
  const Bytes rows = ::rowed(cells), foretold = fine(cells);
  const Flag shorter = foretold.size() < rows.size();
  const Bytes &packed = shorter ? foretold : rows;
  BYTES::whole(out, shorter ? ::FORETOLD : ::ROWED);
  BYTES::raw(out, packed.data(), packed.size());
}

auto PHOTO::JOURNAL::shade(BYTES::Body &body) -> Shade {
  Cells cells{};
  switch (BYTES::whole(body, 0, ::FORETOLD)) {
    case ::EVEN:
      cells.fill(Channel(BYTES::whole(body, 1, PALETTE::WHOLE)));
      break;
    case ::ROWED:
      ::rowed(body, cells);
      break;
    default:
      fine(body, cells);
  }
  if (!body.good) return nullptr;
  return std::make_shared<const Cells>(cells);
}
