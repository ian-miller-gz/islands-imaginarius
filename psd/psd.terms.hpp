// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "psd.bytes.hpp"

namespace PHOTO::PSD {

using Terms = Map<String, double>;

using Words = Map<String, String>;

auto terms(Body body) -> Terms;
auto words(Body body) -> Words;

auto number(const Terms &terms, const String &path) -> double;

void begin(Bytes &out, Whole count);
void nested(Bytes &out, STRING::Hot key, STRING::Hot kind, Whole count);
void number(Bytes &out, STRING::Hot key, std::int64_t value);
void real(Bytes &out, STRING::Hot key, double value);
void tick(Bytes &out, STRING::Hot key, Flag on);
void measure(Bytes &out, STRING::Hot key, STRING::Hot unit, double value);
void word(Bytes &out, STRING::Hot key, STRING::Hot kind, STRING::Hot value);
void line(Bytes &out, STRING::Hot key, const String &text);
void list(Bytes &out, STRING::Hot key, Whole count);
void item(Bytes &out, STRING::Hot kind, Whole count);

}  // namespace PHOTO::PSD
