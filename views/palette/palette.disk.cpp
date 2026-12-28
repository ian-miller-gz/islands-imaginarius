// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.disk.hpp"

#include <filesystem>
#include <memory>

#include "../../disk.hpp"
#include "../../work.hpp"

namespace {
using namespace PHOTO;
using VIEWS::PALETTE::STORE::Tell;
using VIEWS::PALETTE::STORE::Told;
namespace FILING = SESSION::FILING;
using Path = std::filesystem::path;
namespace FORMS = PALETTE::FILING;

constexpr STRING::Hot HEX = ".hex", GPL = ".gpl";

auto answered(DISK::Answer answer) -> FILING::Answer {
  switch (answer) {
    case DISK::DONE:
      return FILING::DONE;
    case DISK::ABSENT:
      return FILING::ABSENT;
    case DISK::UNREADABLE:
      return FILING::UNREADABLE;
    case DISK::UNWRITABLE:
      return FILING::UNWRITABLE;
    case DISK::FULL:
      return FILING::FULL;
    case DISK::LARGE:
      return FILING::ALIEN;
    default:
      return FILING::BROKEN;
  }
}

auto found(const String &path) -> Told {
  Vector<Byte> bytes;
  const DISK::Answer answer = DISK::read(path, bytes, FORMS::LARGEST);
  if (answer != DISK::DONE) return {.answer = ::answered(answer)};
  const FORMS::Read read = FORMS::read(bytes, Path(path).stem().string());
  if (read.form == FORMS::NEITHER) return {.answer = FILING::ALIEN};
  return {FILING::DONE, path, read.palette, read.left};
}

auto formed(const String &path) -> FORMS::Form {
  const String ending = Path(path).extension().string();
  return PALETTE::NAMES::folded(ending) == ::HEX ? FORMS::HEX : FORMS::GPL;
}

auto written(const String &path, const PALETTE::Palette &palette, Flag replace)
  -> Told {
  const String whole = Path(path).extension().empty() ? path + ::GPL : path;
  const String own = DISK::followed(whole);
  DISK::Stand stand;
  const Flag stands = DISK::stand(own, stand) == DISK::DONE;
  if (stands && stand.folder) return {.answer = FILING::UNWRITABLE};
  if (stands && !replace) return {.answer = FILING::STANDS, .path = whole};
  const String text = FORMS::written(palette, ::formed(own));
  const auto *first = reinterpret_cast<const Byte *>(text.data());
  const DISK::Answer answer =
    DISK::replace(own, {first, first + text.size()}, true);
  return {.answer = ::answered(answer), .path = whole};
}

void ask(const std::function<Told()> &made, const Tell &tell) {
  const auto told = std::make_shared<Told>();
  WORK::SAVES::ask(
    {.turn = [told, made] { return *told = made(), true; },
     .land = [told, tell] { tell(*told); },
     .drop = [] {}});
}

}  // namespace

void PHOTO::VIEWS::PALETTE::STORE::fetch(const String &path, const Tell &tell) {
  ::ask([path] { return ::found(path); }, tell);
}

void PHOTO::VIEWS::PALETTE::STORE::write(
  const String &path, const PHOTO::PALETTE::Palette &palette, Flag replace,
  const Tell &tell) {
  ::ask(
    [path, palette, replace] { return ::written(path, palette, replace); },
    tell);
}
