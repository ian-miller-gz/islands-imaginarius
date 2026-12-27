// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../composite.hpp"
#include "session.export.coding.hpp"

using namespace PHOTO;

auto PHOTO::SESSION::EXPORT::alike(
  const PICTURE::Picture &one, const PICTURE::Picture &other) -> Flag {
  return one.size == other.size && one.dots == other.dots &&
         COMPOSITE::changed(one, other).tiles.empty();
}

auto PHOTO::SESSION::EXPORT::alike(
  const PICTURE::Picture &one, const PICTURE::Picture &other,
  const Choice &choice) -> Flag {
  const auto *format = PHOTO::EXPORT::format(choice.format);
  if (format == nullptr || format->layered == nullptr) return alike(one, other);
  return one.aimed == other.aimed &&
         PICTURE::none({.before = one, .after = other});
}
