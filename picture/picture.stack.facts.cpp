// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "picture.stack.hpp"
#include "picture.tree.hpp"

namespace {
using namespace PHOTO;

struct Named {
  STRING::Hot act = "";
  auto (*same)(const PICTURE::Facts &, const PICTURE::Facts &)
    -> Flag = nullptr;
};

template <auto... Fact>
auto same(const PICTURE::Facts &one, const PICTURE::Facts &other) -> Flag {
  return ((one.*Fact == other.*Fact) && ...);
}

using PICTURE::Facts;
constexpr Named ACTS[] = {
  {"act.opacity", ::same<&Facts::opacity>},
  {"act.fill", ::same<&Facts::fill>},
  {"act.blend", ::same<&Facts::blend>},
  {"act.layer.shown", ::same<&Facts::shown>},
  {"act.lock",
   ::same<&Facts::locked, &Facts::clear, &Facts::paint, &Facts::place>},
  {"act.layer.name", ::same<&Facts::name>},
  {"act.mask.off", ::same<&Facts::masked>},
  {"act.density", ::same<&Facts::density>},
  {"act.mask.link", ::same<&Facts::linked>}};

auto near(Whole value, Whole by) -> Whole { return (value + by / 2) / by; }

}  // namespace

auto PHOTO::PICTURE::STACK::changed(
  const Picture &picture, const Vector<Change> &changes) -> Edit {
  Picture after = picture;
  STRING::Hot act = "";
  for (const auto &[layer, facts] : changes) {
    const Whole place = PICTURE::place(after, layer);
    if (place == NONE) continue;
    for (const auto &[name, same] : ::ACTS)
      if (*act == '\0' && !same(after.layers[place].facts, facts)) act = name;
    after.layers[place].facts = facts;
  }
  return edit(STACKED, picture, std::move(after), act);
}

auto PHOTO::PICTURE::STACK::alone(const Picture &picture, Whole layer)
  -> Vector<Change> {
  Vector<Change> changes;
  const auto [from, count] = TREE::span(picture, layer);
  const auto wanted = [&](Whole place, const Layer &one) {
    if (place >= from && place < from + count) return true;
    const auto [low, held] = TREE::span(picture, one.number);
    return from >= low && from < low + held;
  };
  for (Whole place = 0; place < picture.layers.size(); ++place) {
    const Layer &one = picture.layers[place];
    if (one.facts.shown == wanted(place, one)) continue;
    changes.push_back({one.number, one.facts});
    changes.back().facts.shown = !one.facts.shown;
  }
  return changes;
}

auto PHOTO::PICTURE::STACK::kept(Whole percent) -> Channel {
  return Channel(::near(percent * PALETTE::WHOLE, FULL));
}

auto PHOTO::PICTURE::STACK::percent(Channel opacity) -> Whole {
  return ::near(opacity * FULL, PALETTE::WHOLE);
}
