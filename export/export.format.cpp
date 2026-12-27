// SPDX-License-Identifier: AGPL-3.0-or-later
#include "export.format.hpp"

#include <algorithm>

namespace {
using namespace PHOTO::EXPORT;

auto filed() -> Vector<Format> & {
  static Vector<Format> all;
  return all;
}

}  // namespace

auto PHOTO::EXPORT::offer(const Format &format) -> Flag {
  const auto same = [&](const Format &one) {
    return STRING::Cold(one.name) == format.name;
  };
  std::erase_if(::filed(), same);
  const auto at =
    std::ranges::upper_bound(::filed(), format.rank, {}, &Format::rank);
  ::filed().insert(at, format);
  return true;
}

auto PHOTO::EXPORT::formats() -> const Vector<Format> & { return ::filed(); }

auto PHOTO::EXPORT::format(const String &name) -> const Format * {
  for (const Format &one : ::filed())
    if (name == one.name) return &one;
  return nullptr;
}

auto PHOTO::EXPORT::ended(const String &ending) -> const Format * {
  if (ending.empty()) return nullptr;
  for (const Format &one : ::filed())
    if (ending == one.ending || ending == one.also) return &one;
  return nullptr;
}
