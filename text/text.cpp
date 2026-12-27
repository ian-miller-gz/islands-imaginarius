// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "text.internal.hpp"

namespace {
using namespace PHOTO;

constexpr Whole WIDTH = std::string_view(TEXT::HOLE).size();

}  // namespace

auto PHOTO::TEXT::held() -> Catalogue & {
  static Catalogue catalogue;
  return catalogue;
}

auto PHOTO::TEXT::get(const String &id) -> const String & {
  Catalogue &catalogue = held();
  const auto found = catalogue.places.find(id);
  if (found != catalogue.places.end())
    return catalogue.rows[found->second].second;
  return catalogue.missed.try_emplace(id, id).first->second;
}

auto PHOTO::TEXT::stated(const String &id) -> Flag {
  return held().places.contains(id);
}

auto PHOTO::TEXT::fill(const String &id, const Vector<String> &parts)
  -> String {
  String text = get(id);
  Whole at = 0;
  for (const String &part : parts) {
    at = text.find(HOLE, at);
    if (at == String::npos) break;
    text.replace(at, ::WIDTH, part);
    at += part.size();
  }
  return text;
}

auto PHOTO::TEXT::GET::rows() -> const Vector<std::pair<String, String>> & {
  return held().rows;
}

auto PHOTO::TEXT::GET::generation() -> Whole { return held().generation; }
