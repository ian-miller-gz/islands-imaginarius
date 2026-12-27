// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>

#include "export.deflate.internal.hpp"
#include "export.parts.hpp"
#include "export.png.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::EXPORT;
using PICTURE::Colour;

constexpr Whole LARGE = 4'000'000, THOROUGH = 128, QUICK = 8, RANK = 10;
constexpr Whole LONG = 6;
constexpr Whole FULL = 524288;
constexpr STRING::Cold SIGN = "\x78\x01";

struct Work {
  Look look;
  PNG::Kind kind = PNG::RGBA;
  Whole rows = 0;
  Vector<DEFLATE::Piece> pieces;
};

auto raw(const Work &work, const Colour *from, Whole rows, Flag first)
  -> Vector<Byte> {
  const Whole wide = work.look.size.w;
  Vector<Byte> raw;
  raw.reserve(rows * (1 + wide * (work.kind == PNG::INDEXED ? 1 : 4)));
  for (Whole y = 0; y < rows; ++y, from += wide) {
    if (work.kind == PNG::INDEXED) raw.push_back({});
    const Colour *above = first && y == 0 ? nullptr : from - wide;
    const Vector<Byte> row =
      work.kind == PNG::INDEXED
        ? PNG::indexed(from, wide, work.look.colours)
        : PNG::filtered(from, above, wide, work.kind == PNG::RGBA);
    raw.insert(raw.end(), row.begin(), row.end());
  }
  return raw;
}

auto made(Work &work, const Colour *from, Whole rows, Whole number)
  -> Vector<Byte> {
  const auto [w, h] = work.look.size;
  const Flag last = number + 1 == work.pieces.size();
  DEFLATE::Piece piece = DEFLATE::piece(
    ::raw(work, from, rows, number == 0), last,
    w * h < ::LARGE ? ::THOROUGH : ::QUICK,
    work.kind == PNG::INDEXED ? DEFLATE::LEAST : ::LONG);
  if (number == 0)
    piece.bytes.insert(piece.bytes.begin(), ::SIGN.begin(), ::SIGN.end());
  Vector<Byte> file;
  PNG::chunk(file, "IDAT", piece.bytes);
  piece.bytes = {};
  work.pieces[number] = std::move(piece);
  return file;
}

auto begun(const Look &look) -> Writer {
  const auto work = std::make_shared<Work>(look);
  std::ranges::sort(work->look.colours, before);
  if (!look.colours.empty())
    work->kind = PNG::INDEXED;
  else if (!look.clear)
    work->kind = PNG::RGB;
  const Whole band =
    BAND * (1 + look.size.w * (work->kind == PNG::INDEXED ? 1 : 3));
  work->rows = BAND * std::max(Whole{1}, ::FULL / band);
  work->pieces.resize((look.size.h + work->rows - 1) / work->rows);
  return writer(
    {.size = look.size,
     .rows = work->rows,
     .head = PNG::head(work->look, work->kind),
     .make = [work](
               const Colour *from, Whole rows,
               Whole number) { return ::made(*work, from, rows, number); },
     .tail = [work] { return PNG::tail(work->pieces); }});
}

const Flag filed = offer(
  {.name = "png",
   .title = "PNG",
   .ending = ".png",
   .rank = ::RANK,
   .widest = PNG::WIDEST,
   .clear = true,
   .begin = ::begun});

}  // namespace
