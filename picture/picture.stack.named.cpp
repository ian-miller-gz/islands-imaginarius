// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.stack.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
namespace NAMES = PALETTE::NAMES;

constexpr STRING::Hot FIRST = "Layer", GROUPED = "Group", COPY = " copy";
constexpr std::string_view DIGITS = "0123456789";

auto names(const Picture &picture) -> Vector<String> {
  Vector<String> names;
  for (const Layer &layer : picture.layers) names.push_back(layer.facts.name);
  return names;
}

auto copied(const String &name) -> String {
  const Whole last = name.find_last_not_of(::DIGITS);
  if (last != String::npos && last + 1 < name.size() && name[last] == ' ')
    if (const String stem = name.substr(0, last); stem.ends_with(::COPY))
      return stem;
  return name.ends_with(::COPY) ? name : name + ::COPY;
}

}  // namespace

auto PHOTO::PICTURE::STACK::named(const Picture &picture, const String &wanted)
  -> String {
  return NAMES::free(::names(picture), wanted);
}

auto PHOTO::PICTURE::STACK::typed(const String &text) -> String {
  return NAMES::typed(text);
}

auto PHOTO::PICTURE::STACK::blank(const Picture &picture) -> Layer {
  return {
    .number = picture.next,
    .facts = {.name = NAMES::next(::names(picture), ::FIRST)},
    .tiles = {picture.size, nullptr}};
}

auto PHOTO::PICTURE::STACK::holding(const Picture &picture) -> Layer {
  Layer group = blank(picture);
  group.facts.name = NAMES::next(::names(picture), ::GROUPED);
  group.facts.blend = PASS;
  group.form = GROUP;
  return group;
}

auto PHOTO::PICTURE::STACK::twin(const Picture &picture, Whole layer) -> Layer {
  Layer twin = PICTURE::layer(picture, layer);
  twin.number = picture.next;
  twin.facts.name = named(picture, ::copied(twin.facts.name));
  twin.facts.locked = false;
  return twin;
}
