// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "psd.terms.hpp"

namespace {
using namespace PHOTO::PSD;

constexpr Whole NUMBER = 4, VERSION = 16;

void headed(Bytes &out, std::string_view kind, Whole count) {
  put(out, 1, ::NUMBER);
  put(out, 0, 2);
  put(out, 0, ::NUMBER);
  put(out, kind);
  put(out, std::int64_t(count), ::NUMBER);
}

void named(Bytes &out, std::string_view name) {
  put(out, name.size() == ::NUMBER ? 0 : std::int64_t(name.size()), ::NUMBER);
  put(out, name);
}

void keyed(Bytes &out, std::string_view key, std::string_view kind) {
  ::named(out, key);
  put(out, kind);
}

}  // namespace

void PHOTO::PSD::begin(Bytes &out, Whole count) {
  put(out, std::int64_t(::VERSION), ::NUMBER);
  ::headed(out, "null", count);
}

void PHOTO::PSD::nested(
  Bytes &out, STRING::Hot key, STRING::Hot kind, Whole count) {
  ::keyed(out, key, "Objc");
  ::headed(out, kind, count);
}

void PHOTO::PSD::number(Bytes &out, STRING::Hot key, std::int64_t value) {
  ::keyed(out, key, "long");
  put(out, value, ::NUMBER);
}

void PHOTO::PSD::real(Bytes &out, STRING::Hot key, double value) {
  ::keyed(out, key, "doub");
  real(out, value);
}

void PHOTO::PSD::tick(Bytes &out, STRING::Hot key, Flag on) {
  ::keyed(out, key, "bool");
  put(out, on ? 1 : 0, 1);
}

void PHOTO::PSD::measure(
  Bytes &out, STRING::Hot key, STRING::Hot unit, double value) {
  ::keyed(out, key, "UntF");
  put(out, unit);
  real(out, value);
}

void PHOTO::PSD::word(
  Bytes &out, STRING::Hot key, STRING::Hot kind, STRING::Hot value) {
  ::keyed(out, key, "enum");
  ::named(out, kind);
  ::named(out, value);
}

void PHOTO::PSD::line(Bytes &out, STRING::Hot key, const String &text) {
  ::keyed(out, key, "TEXT");
  wide(out, text);
}

void PHOTO::PSD::list(Bytes &out, STRING::Hot key, Whole count) {
  ::keyed(out, key, "VlLs");
  put(out, std::int64_t(count), ::NUMBER);
}

void PHOTO::PSD::item(Bytes &out, STRING::Hot kind, Whole count) {
  put(out, "Objc");
  ::headed(out, kind, count);
}
