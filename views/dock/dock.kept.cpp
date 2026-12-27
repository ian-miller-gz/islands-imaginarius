// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <sstream>

#include "../../session.hpp"
#include "dock.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;
using DOCK::Stand;
using DOCK::Stands;
using SESSION::VALUES::Row;

constexpr Float LEAST = 0.01f, MOST = 1.0f;

using Read = auto (*)(const String &word, Stand &stand) -> Flag;
using Said = auto (*)(const Stand &stand) -> String;

auto shared(const String &word, Stand &stand) -> Flag {
  const auto share = SESSION::VALUES::held(word, ::LEAST, ::MOST);
  stand.share = share.value_or(stand.share);
  return share.has_value();
}

auto folded(const String &word, Stand &stand) -> Flag {
  stand.folded = word == "1";
  return word == "0" || word == "1";
}

auto fronted(const String &word, Stand &stand) -> Flag {
  stand.front = word;
  return true;
}

auto share(const Stand &stand) -> String {
  return std::format("{:.4f}", stand.share);
}

auto fold(const Stand &stand) -> String { return stand.folded ? "1" : "0"; }

auto front(const Stand &stand) -> String { return stand.front; }

template <Said SAID>
auto said(const Stands &stands) -> String {
  String line;
  for (const Stand &stand : stands)
    line += (line.empty() ? "" : " ") + SAID(stand);
  return line;
}

template <Said SAID>
auto got(Whole) -> String {
  return ::said<SAID>(DOCK::stands());
}

template <Read READ>
auto set(Whole, const String &value) -> Flag {
  Stands after = DOCK::stands();
  std::istringstream words(value);
  for (Stand &stand : after)
    if (String word; !(words >> word) || !READ(word, stand)) return false;
  DOCK::stands() = after;
  return true;
}

template <Said SAID, Read READ>
auto row(STRING::Hot key) -> Row {
  return {
    .key = key,
    .first = ::said<SAID>(DOCK::first()),
    .get = ::got<SAID>,
    .set = ::set<READ>};
}

const Flag filed =
  SESSION::VALUES::offer(::row<::share, ::shared>("dock.shares")) &&
  SESSION::VALUES::offer(::row<::fold, ::folded>("dock.folded")) &&
  SESSION::VALUES::offer(::row<::front, ::fronted>("dock.fronts"));

}  // namespace

auto PHOTO::VIEWS::DOCK::first() -> const Stands & {
  static const Stands stands = {
    {{0.24f, false, "colour"},
     {0.285f, false, "properties"},
     {0.475f, false, "layers"}}};
  return stands;
}

auto PHOTO::VIEWS::DOCK::stands() -> Stands & {
  static Stands stands = first();
  return stands;
}
