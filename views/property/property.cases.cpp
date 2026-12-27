// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "property.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PROPERTY::Case;

auto filed() -> Vector<Case> & {
  static Vector<Case> rows;
  return rows;
}

}  // namespace

auto PHOTO::VIEWS::PROPERTY::offer(const Case &one) -> Flag {
  Vector<Case> &rows = ::filed();
  rows.insert(
    std::ranges::upper_bound(rows, one.rank, {}, &Case::rank), one);
  return true;
}

auto PHOTO::VIEWS::PROPERTY::seen() -> const PICTURE::Picture & {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  return VECTOR::GET::standing(front)
           ? SURFACE::GET::shown(front)
           : SESSION::DOCUMENTS::GET::picture(front);
}

auto PHOTO::VIEWS::PROPERTY::found(const PICTURE::Picture &picture)
  -> const Case * {
  if (picture.layers.empty()) return nullptr;
  const auto at = std::ranges::find_if(
    ::filed(), [&](const Case &one) { return one.suits(picture); });
  return at == ::filed().end() ? nullptr : &*at;
}
