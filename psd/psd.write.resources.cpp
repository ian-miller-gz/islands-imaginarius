// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "psd.write.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr Whole NUMBER = 4, SHORT = 2;
constexpr double PARTS = 65536;
constexpr Integer SPACED = 576;
constexpr STRING::Hot OWN = "Imaginarius", CLEARED = "Transparency";

void put(Bytes &out, Resource number, const Bytes &body) {
  PSD::put(out, MARK);
  PSD::put(out, number, ::SHORT);
  PSD::put(out, 0, ::SHORT);
  PSD::put(out, std::int64_t(body.size()), ::NUMBER);
  PSD::put(out, body);
  fill(out, out.size() - body.size(), ::SHORT);
}

auto dots(Float dots) -> Bytes {
  Bytes body;
  for (Whole way = 0; way < 2; ++way) {
    PSD::put(body, std::llround(double(dots) * ::PARTS), ::NUMBER);
    PSD::put(body, 1, ::SHORT);
    PSD::put(body, 1, ::SHORT);
  }
  return body;
}

auto guides(const Vector<PICTURE::Guide> &all) -> Bytes {
  Bytes body;
  PSD::put(body, 1, ::NUMBER);
  PSD::put(body, ::SPACED, ::NUMBER);
  PSD::put(body, ::SPACED, ::NUMBER);
  PSD::put(body, std::int64_t(all.size()), ::NUMBER);
  for (const auto &[upright, at] : all) {
    PSD::put(body, std::llround(double(at) * double(GUIDED)), ::NUMBER);
    PSD::put(body, upright ? 0 : 1, 1);
  }
  return body;
}

auto named(const Work &work, Flag clear) -> Vector<String> {
  Vector<String> names;
  if (clear) names.push_back(::CLEARED);
  for (const auto &[name, mask] : work.picture.saved) names.push_back(name);
  return names;
}

auto version() -> Bytes {
  Bytes body;
  PSD::put(body, 1, ::NUMBER);
  PSD::put(body, 1, 1);
  wide(body, ::OWN);
  wide(body, ::OWN);
  PSD::put(body, 1, ::NUMBER);
  return body;
}

}  // namespace

void PHOTO::PSD::resources(Bytes &out, const Work &work, Flag clear) {
  const auto &picture = work.picture;
  const Whole at = out.size();
  put(out, 0, ::NUMBER);
  ::put(out, RESOLUTION, ::dots(picture.dots));
  Bytes narrow, broad, aimed;
  for (const String &name : ::named(work, clear)) {
    counted(narrow, name, 1);
    wide(broad, name);
  }
  if (!broad.empty()) {
    ::put(out, NAMES, narrow);
    ::put(out, WIDENAMES, broad);
  }
  const auto found = std::ranges::find_if(work.records, [&](const Record &one) {
    return one.place == PICTURE::place(picture, picture.aimed);
  });
  if (found != work.records.end()) {
    put(aimed, found - work.records.begin(), ::SHORT);
    ::put(out, AIMED, aimed);
  }
  if (!picture.guides.empty()) ::put(out, GUIDES, ::guides(picture.guides));
  ::put(out, VERSION, ::version());
  length(out, at);
}
