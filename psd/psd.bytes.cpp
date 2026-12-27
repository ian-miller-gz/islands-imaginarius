// SPDX-License-Identifier: AGPL-3.0-or-later
#include <bit>
#include <cmath>
#include <cstdint>

#include "psd.bytes.hpp"

namespace {
using namespace PHOTO::PSD;

constexpr Whole EIGHT = 8;

}  // namespace

auto PHOTO::PSD::body(const Bytes &bytes) -> Body {
  return {bytes.data(), bytes.data() + bytes.size()};
}

void PHOTO::PSD::refuse(Body &body) {
  body.good = false;
  body.at = body.end;
}

auto PHOTO::PSD::left(const Body &body) -> Whole {
  return Whole(body.end - body.at);
}

auto PHOTO::PSD::raw(Body &body, Whole count) -> const Byte * {
  if (!body.good || count > left(body)) {
    refuse(body);
    return nullptr;
  }
  const Byte *at = body.at;
  body.at += count;
  return at;
}

auto PHOTO::PSD::part(Body &body, Whole count) -> Body {
  const Byte *at = raw(body, count);
  return {at, at == nullptr ? nullptr : at + count, body.good};
}

auto PHOTO::PSD::whole(Body &body, Whole count) -> Whole {
  const Byte *at = raw(body, count);
  Whole value = 0;
  for (Whole one = 0; at != nullptr && one < count; ++one)
    value = value << ::EIGHT | std::uint8_t(at[one]);
  return value;
}

auto PHOTO::PSD::integer(Body &body, Whole count) -> Integer {
  const Whole above = (sizeof(std::int64_t) - count) * ::EIGHT;
  return Integer(std::int64_t(whole(body, count) << above) >> above);
}

auto PHOTO::PSD::real(Body &body) -> double {
  const auto bits = std::uint64_t(whole(body, sizeof(double)));
  const double value = std::bit_cast<double>(bits);
  return std::isfinite(value) ? value : 0;
}

void PHOTO::PSD::put(Bytes &out, std::int64_t value, Whole count) {
  while (count > 0) out.push_back(Byte(Whole(value) >> --count * ::EIGHT));
}

void PHOTO::PSD::put(Bytes &out, std::string_view text) {
  out.insert(out.end(), text.begin(), text.end());
}

void PHOTO::PSD::put(Bytes &out, const Bytes &bytes) {
  out.insert(out.end(), bytes.begin(), bytes.end());
}

void PHOTO::PSD::real(Bytes &out, double value) {
  put(out, std::bit_cast<std::int64_t>(value), sizeof(double));
}

void PHOTO::PSD::fill(Bytes &out, Whole from, Whole by) {
  while ((out.size() - from) % by != 0) out.push_back({});
}

void PHOTO::PSD::length(Bytes &out, Whole at) {
  constexpr Whole ROOM = 4;
  const Whole count = out.size() - at - ROOM;
  for (Whole one = 0; one < ROOM; ++one)
    out[at + one] = Byte(count >> (ROOM - 1 - one) * ::EIGHT);
}
