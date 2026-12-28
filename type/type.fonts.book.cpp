// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <mutex>
#include <tuple>

#include "type.fonts.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;
using Held = std::shared_ptr<const Book>;

struct Mark {
  STRING::Hot word = "";
  Whole weight = 0;
};
constexpr std::array<Mark, 12> WEIGHTS = {
  {{"extralight", 200},
   {"ultralight", 200},
   {"thin", 100},
   {"light", 300},
   {"semibold", 600},
   {"demibold", 600},
   {"extrabold", 800},
   {"ultrabold", 800},
   {"bold", 700},
   {"medium", 500},
   {"black", 900},
   {"heavy", 900}}};
constexpr std::array<STRING::Hot, 6> PLAIN = {"Noto Sans",       "DejaVu Sans",
                                              "Liberation Sans", "Segoe UI",
                                              "Arial",           "Helvetica"};
constexpr Whole USUAL = 5;

struct Shelf {
  std::mutex guard;
  Held book = std::make_shared<const Book>();
};

auto shelf() -> Shelf & {
  static Shelf shelf;
  return shelf;
}

auto apart(Whole one, Whole other) -> Whole {
  return one > other ? one - other : other - one;
}

}  // namespace

auto PHOTO::FONTS::lowered(String text) -> String {
  for (Byte &one : text)
    if (one >= 'A' && one <= 'Z') one = Byte(one - 'A' + 'a');
  return text;
}

auto PHOTO::FONTS::kind(const String &style) -> Kind {
  String words = lowered(style);
  std::erase_if(words, [](Byte one) { return one == ' ' || one == '-'; });
  Kind kind;
  kind.slanted = words.contains("italic") || words.contains("oblique");
  for (const ::Mark &one : ::WEIGHTS)
    if (words.contains(one.word)) return {one.weight, kind.slanted};
  return kind;
}

void PHOTO::FONTS::publish(std::shared_ptr<const Book> book) {
  if (book == nullptr) return;
  const std::scoped_lock held(::shelf().guard);
  ::shelf().book.swap(book);
}

auto PHOTO::FONTS::book() -> std::shared_ptr<const Book> {
  const std::scoped_lock held(::shelf().guard);
  return ::shelf().book;
}

auto PHOTO::FONTS::families(const Book &book) -> Vector<String> {
  Vector<String> families;
  for (const Face &face : book.faces)
    if (families.empty() || families.back() != face.family)
      families.push_back(face.family);
  return families;
}

auto PHOTO::FONTS::face(
  const Book &book, const String &family, const String &style) -> const Face * {
  const Kind asked = kind(style);
  const auto far = [&](const Face &face) {
    return std::tuple(
      face.style != style, face.slanted != asked.slanted,
      ::apart(face.weight, asked.weight), ::apart(face.breadth, ::USUAL));
  };
  const Face *nearest = nullptr;
  for (const Face &face : book.faces)
    if (face.family == family && (!nearest || far(face) < far(*nearest)))
      nearest = &face;
  return nearest;
}

auto PHOTO::FONTS::first(const Book &book) -> Face {
  for (const STRING::Hot family : ::PLAIN)
    if (const Face *one = face(book, family, "Regular")) return *one;
  if (!book.faces.empty()) return book.faces.front();
  return {"DejaVu Sans Mono", "Book", COMMON::ASSETS::FONTS + "mono.ttf"};
}
