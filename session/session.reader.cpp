// SPDX-License-Identifier: AGPL-3.0-or-later
#include "session.reader.hpp"

#include <algorithm>
#include <string_view>

namespace {
using namespace PHOTO::SESSION;

auto readers() -> Vector<READER::Reader> & {
  static Vector<READER::Reader> readers;
  return readers;
}

}  // namespace

auto PHOTO::SESSION::READER::offer(const Reader &reader) -> Flag {
  Vector<Reader> &all = ::readers();
  const auto same = std::ranges::find(
    all, std::string_view(reader.name),
    [](const Reader &one) { return std::string_view(one.name); });
  if (same == all.end())
    all.push_back(reader);
  else
    *same = reader;
  return true;
}

auto PHOTO::SESSION::READER::reader(const Vector<Byte> &first)
  -> const Reader * {
  const Vector<Reader> &all = ::readers();
  const auto found = std::ranges::find_if(
    all, [&first](const Reader &one) { return one.owns(first); });
  return found == all.end() ? nullptr : &*found;
}
