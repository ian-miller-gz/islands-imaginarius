// SPDX-License-Identifier: AGPL-3.0-or-later
#include "export.parts.hpp"

#include <algorithm>
#include <memory>
#include <utility>

namespace {
using namespace PHOTO::EXPORT;
using PHOTO::PICTURE::Colour;

constexpr Whole PARTS = 16, ROWS = 4 * BAND;

struct Work {
  Parts parts;
  Vector<Colour> held;
  Whole made = 0;
  Flag begun = false;
};

void added(Vector<Byte> &out, const Vector<Byte> &bytes) {
  out.insert(out.end(), bytes.begin(), bytes.end());
}

void passed(Work &work, Whole rows) {
  const Whole wide = work.parts.size.w;
  const Whole gone = work.made == 0 ? rows - 1 : rows;
  work.held.erase(
    work.held.begin(), work.held.begin() + std::ptrdiff_t(gone * wide));
  work.made += rows;
}

auto made(Work &work, Whole rows, const Share &share, Vector<Byte> &out)
  -> Flag {
  const Parts &parts = work.parts;
  const Whole count = (rows + parts.rows - 1) / parts.rows;
  const Whole first = work.made / parts.rows;
  const Colour *from = work.held.data() + (work.made == 0 ? 0 : parts.size.w);
  Vector<Vector<Byte>> all(count);
  const Flag whole = share(count, [&](Whole part) {
    const Whole at = part * parts.rows;
    all[part] = parts.make(
      from + at * parts.size.w, std::min(parts.rows, rows - at), first + part);
    return true;
  });
  if (!whole) return false;
  for (const Vector<Byte> &each : all) ::added(out, each);
  ::passed(work, rows);
  return true;
}

auto taken(
  Work &work, const Vector<Colour> &rows, const Share &share, Vector<Byte> &out)
  -> Flag {
  if (!std::exchange(work.begun, true)) ::added(out, work.parts.head);
  work.held.insert(work.held.end(), rows.begin(), rows.end());
  const Whole waiting =
    work.held.size() / work.parts.size.w - (work.made == 0 ? 0 : 1);
  if (waiting == 0) return true;
  if (work.made + waiting >= work.parts.size.h)
    return ::made(work, waiting, share, out);
  if (waiting < std::max(::ROWS, ::PARTS * work.parts.rows)) return true;
  return ::made(work, waiting - waiting % work.parts.rows, share, out);
}

}  // namespace

auto PHOTO::EXPORT::writer(Parts parts) -> Writer {
  const auto work = std::make_shared<Work>(std::move(parts));
  return {
    .add = [work](
             const Vector<Colour> &rows, const Share &share,
             Vector<Byte> &out) { return ::taken(*work, rows, share, out); },
    .end =
      [work](const Share &, Vector<Byte> &out) {
        if (work->parts.tail) ::added(out, work->parts.tail());
        return true;
      }};
}
