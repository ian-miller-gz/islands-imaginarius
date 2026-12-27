// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>

#include "type.tables.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;
using namespace PHOTO::FONTS::TABLES;

constexpr Whole FAMILY = 1, STYLE = 2, WIDEFAMILY = 16, WIDESTYLE = 17;
constexpr Whole HEAD = 6, RECORD = 12, LATIN = 1, UNICODES = 0, WINDOWS = 3;
constexpr Whole AMERICAN = 0x0409, ENGLISH = 0x09, LANGUAGE = 0xFF;
constexpr Whole SLANTS = 0x0201;
constexpr Whole WHOLE = 10;

struct Name {
  String text;
  Whole worth = 0;
};

auto worth(Whole platform, Whole language) -> Whole {
  if (platform == ::WINDOWS && language == ::AMERICAN) return 5;
  if (platform == ::WINDOWS && (language & ::LANGUAGE) == ::ENGLISH) return 4;
  if (platform == ::UNICODES) return 3;
  if (platform == ::LATIN && language == 0) return 2;
  return platform == ::WINDOWS ? 1 : 0;
}

using Names = std::array<Name, WIDESTYLE + 1>;

auto told(const Vector<Byte> &bytes) -> Names {
  Names names;
  const Whole count = two(bytes, 2), texts = two(bytes, 4);
  for (Whole one = 0; one < count; ++one) {
    const Whole at = ::HEAD + one * ::RECORD;
    const Whole platform = two(bytes, at), number = two(bytes, at + 6);
    const Whole worth = ::worth(platform, two(bytes, at + 4));
    if (number >= names.size() || worth <= names[number].worth) continue;
    const Whole size = two(bytes, at + 8), from = texts + two(bytes, at + 10);
    names[number] = {
      platform == ::LATIN ? singles(bytes, from, size)
                          : pairs(bytes, from, size),
      worth};
  }
  return names;
}

auto lettered(const String &path, const Table &table) -> Flag {
  const Vector<Byte> bytes = TABLES::bytes(path, {table.from, 4 + 8 * 64});
  for (Whole at = 4; at < 4 + 8 * std::min(two(bytes, 2), Whole{64}); at += 8) {
    const Whole platform = two(bytes, at), kind = two(bytes, at + 2);
    if (platform == ::UNICODES) return true;
    if (platform == ::WINDOWS && (kind == 1 || kind == ::WHOLE)) return true;
  }
  return false;
}

auto named(const String &path, const List &list) -> Face {
  const Names names = ::told(TABLES::bytes(path, list.names));
  const auto either = [&](Whole wide, Whole plain) {
    return names[names[wide].text.empty() ? plain : wide].text;
  };
  Face face{either(::WIDEFAMILY, ::FAMILY), either(::WIDESTYLE, ::STYLE), path};
  if (face.style.empty()) face.style = "Regular";
  const Vector<Byte> system = TABLES::bytes(path, list.system);
  if (const Whole weight = two(system, 4)) face.weight = weight;
  if (const Whole breadth = two(system, 6)) face.breadth = breadth;
  face.slanted = (two(system, 62) & ::SLANTS) != 0;
  return face;
}

}  // namespace

auto PHOTO::FONTS::names(const String &path) -> Vector<Face> {
  Vector<Face> faces;
  const Vector<List> lists = TABLES::lists(path);
  for (Whole index = 0; index < lists.size(); ++index) {
    const List &list = lists[index];
    if (list.start == NONE || !::lettered(path, list.letters)) continue;
    Face face = ::named(path, list);
    face.index = index;
    if (!face.family.empty()) faces.push_back(std::move(face));
  }
  return faces;
}
