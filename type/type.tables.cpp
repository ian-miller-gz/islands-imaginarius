// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <string_view>

#include "../disk.hpp"
#include "type.tables.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS::TABLES;

constexpr Whole HEAD = 12, RECORD = 16, MOST = 256;
constexpr Whole PLAIN = 0x00010000;
constexpr std::array<std::string_view, 6> NEEDED = {"cmap", "head", "hhea",
                                                    "hmtx", "maxp", "name"};

auto stretch(const String &path, Whole from, Whole count) -> Vector<Byte> {
  Vector<Byte> bytes;
  if (DISK::part(path, from, count, bytes) != DISK::DONE) return {};
  return bytes;
}

auto tag(const Vector<Byte> &bytes, Whole at) -> std::string_view {
  if (at + 4 > bytes.size()) return "";
  return {bytes.data() + at, 4};
}

auto known(const Vector<Byte> &head) -> Flag {
  const std::string_view kind = ::tag(head, 0);
  return four(head, 0) == ::PLAIN || kind == "OTTO" || kind == "true";
}

auto starts(const String &path) -> Vector<Whole> {
  const Vector<Byte> head = ::stretch(path, 0, ::HEAD + 4 * ::MOST);
  if (::known(head)) return {0};
  if (::tag(head, 0) != "ttcf") return {};
  Vector<Whole> starts;
  for (Whole one = 0; one < std::min(four(head, 8), ::MOST); ++one)
    starts.push_back(four(head, ::HEAD + 4 * one));
  return starts;
}

void note(std::string_view tag, const Table &table, List &list, Whole &met) {
  if (tag == "name") list.names = table;
  if (tag == "OS/2") list.system = table;
  if (tag == "cmap") list.letters = table;
  for (const std::string_view needed : ::NEEDED) met += Whole(tag == needed);
}

auto listed(const String &path, Whole start, Whole size) -> List {
  const Vector<Byte> head = ::stretch(path, start, ::HEAD);
  if (!::known(head)) return {.start = NONE};
  const Whole count = two(head, 4);
  const Vector<Byte> rows = ::stretch(path, start + ::HEAD, count * ::RECORD);
  List list{.start = start};
  Whole met = 0;
  Flag drawn = false;
  for (Whole at = 0; at < rows.size(); at += ::RECORD) {
    const Table table{four(rows, at + 8), four(rows, at + 12)};
    if (table.from + table.count > size) return {.start = NONE};
    const std::string_view tag = ::tag(rows, at);
    drawn = drawn || ((tag == "glyf" || tag == "CFF ") && table.count > 0);
    ::note(tag, table, list, met);
  }
  if (!drawn || met != ::NEEDED.size()) list.start = NONE;
  return list;
}

}  // namespace

auto PHOTO::FONTS::TABLES::two(const Vector<Byte> &bytes, Whole at) -> Whole {
  if (at + 2 > bytes.size()) return 0;
  return Whole(static_cast<unsigned char>(bytes[at])) << 8 |
         Whole(static_cast<unsigned char>(bytes[at + 1]));
}

auto PHOTO::FONTS::TABLES::four(const Vector<Byte> &bytes, Whole at) -> Whole {
  return two(bytes, at) << 16 | two(bytes, at + 2);
}

auto PHOTO::FONTS::TABLES::lists(const String &path) -> Vector<List> {
  DISK::Stand stand;
  if (DISK::stand(path, stand) != DISK::DONE || stand.folder) return {};
  Vector<List> lists;
  for (const Whole start : ::starts(path))
    lists.push_back(::listed(path, start, stand.size));
  return lists;
}

auto PHOTO::FONTS::TABLES::bytes(const String &path, const Table &table)
  -> Vector<Byte> {
  return ::stretch(path, table.from, table.count);
}
