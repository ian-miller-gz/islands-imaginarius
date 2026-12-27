// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <atomic>
#include <format>

#include "type.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;

constexpr Whole KEPT = 32;
constexpr Byte MARK = '#';

struct Record {
  Face face;
  std::shared_ptr<const Font> font;
};
using Records = Vector<Record>;
using Held = std::shared_ptr<const Records>;

auto shelf() -> std::atomic<Held> & {
  static std::atomic<Held> shelf{std::make_shared<const Records>()};
  return shelf;
}

auto same(const Face &one, const Face &other) -> Flag {
  return one.path == other.path && one.index == other.index &&
         one.family == other.family && one.style == other.style;
}

auto agreed(const Face &face) -> Flag {
  return std::ranges::any_of(
    names(face.path), [&](const Face &one) { return ::same(one, face); });
}

void keep(const Record &record) {
  Held old = ::shelf().load();
  for (;;) {
    auto next = std::make_shared<Records>(Records{record});
    for (const Record &one : *old)
      if (next->size() < ::KEPT && !::same(one.face, record.face))
        next->push_back(one);
    if (::shelf().compare_exchange_weak(old, Held(next))) return;
  }
}

auto within(const String &path) -> Flag {
  if (path.contains("..")) return false;
  if (path == COMMON::ASSETS::FONTS + "mono.ttf") return true;
  return std::ranges::any_of(folders(), [&](const String &folder) {
    return path.starts_with(folder + "/");
  });
}

auto placed(const String &family, const String &style, const String &place)
  -> Face {
  const Whole mark = place.rfind(::MARK);
  if (mark == String::npos) return {family, style, place};
  const String index = place.substr(mark + 1);
  return {family, style, place.substr(0, mark), STRING::number<Whole>(index)};
}

}  // namespace

auto PHOTO::FONTS::font(const Face &face) -> std::shared_ptr<const Font> {
  const Held held = ::shelf().load();
  for (const Record &one : *held)
    if (::same(one.face, face)) return one.font;
  const Record made{face, ::agreed(face) ? opened(face) : nullptr};
  ::keep(made);
  return made.font;
}

auto PHOTO::FONTS::plain() -> const std::shared_ptr<const Font> & {
  static const std::shared_ptr<const Font> plain = opened(first({}));
  return plain;
}

auto PHOTO::FONTS::written(const Face &face) -> String {
  return std::format("{}{}{}", face.path, ::MARK, face.index);
}

auto PHOTO::FONTS::found(
  const String &family, const String &style, const String &place) -> Found {
  const Face told = ::placed(family, style, place);
  if (::within(told.path))
    if (auto own = font(told)) return {own, true};
  const std::shared_ptr<const Book> all = book();
  if (const Face *near = face(*all, family, style))
    if (auto own = font(*near)) return {own, true};
  if (const auto own = font(first(*all))) return {own, false};
  return {plain(), false};
}
