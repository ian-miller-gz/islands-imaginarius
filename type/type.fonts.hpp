// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>
#include <memory>

#include "../cartridge.hpp"

namespace PHOTO::FONTS {

struct Face {
  String family, style, path;
  Whole index = 0, weight = 400;
  Flag slanted = false;
  Whole breadth = 5;
  auto operator==(const Face &) const -> Flag = default;
};

struct Font;

struct Book {
  Vector<Face> faces;
  Flag whole = false;
};

auto names(const String &path) -> Vector<Face>;

auto folders(const String &home) -> Vector<String>;

auto folders() -> const Vector<String> &;

auto walked(const Vector<String> &folders, const std::function<Flag()> &halted)
  -> Book;

void publish(std::shared_ptr<const Book> book);

auto book() -> std::shared_ptr<const Book>;

auto families(const Book &book) -> Vector<String>;

auto face(const Book &book, const String &family, const String &style)
  -> const Face *;

auto first(const Book &book) -> Face;

auto font(const Face &face) -> std::shared_ptr<const Font>;

auto holds(const Font &font, const String &words) -> Flag;

auto written(const Face &face) -> String;

struct Found {
  std::shared_ptr<const Font> font;
  Flag own = false;
};

auto found(const String &family, const String &style, const String &place)
  -> Found;

}  // namespace PHOTO::FONTS
