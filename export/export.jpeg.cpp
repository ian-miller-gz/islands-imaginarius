// SPDX-License-Identifier: AGPL-3.0-or-later
#include "export.jpeg.internal.hpp"
#include "export.parts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::EXPORT;
using namespace PHOTO::EXPORT::JPEG;

constexpr Whole RANK = 20;
constexpr STRING::Cold END = "\xFF\xD9";

auto begun(const Look &look) -> Writer {
  const Flag halved = look.quality < FINE;
  const Tables tables = JPEG::tables(look.quality);
  return writer(
    {.size = look.size,
     .rows = halved ? 2 * SIDE : SIDE,
     .head = head(look, tables, halved),
     .make =
       [=](const PICTURE::Colour *from, Whole rows, Whole number) {
         return row(look, tables, halved, from, rows, number);
       },
     .tail = [] { return Vector<Byte>(::END.begin(), ::END.end()); }});
}

const Flag filed = offer(
  {.name = "jpeg",
   .title = "JPEG",
   .ending = ".jpg",
   .rank = ::RANK,
   .widest = WIDEST,
   .quality = true,
   .begin = ::begun,
   .also = ".jpeg"});

}  // namespace
