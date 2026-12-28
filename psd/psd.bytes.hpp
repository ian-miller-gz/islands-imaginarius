// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>
#include <string_view>

#include "../cartridge.hpp"

namespace PHOTO::PSD {

using Bytes = Vector<Byte>;

struct Body {
  const Byte *at = nullptr, *end = nullptr;
  Flag good = true;
};

auto body(const Bytes &bytes) -> Body;

void refuse(Body &body);

auto left(const Body &body) -> Whole;

auto raw(Body &body, Whole count) -> const Byte *;

auto part(Body &body, Whole count) -> Body;

auto whole(Body &body, Whole count) -> Whole;
auto integer(Body &body, Whole count) -> Wide;

auto real(Body &body) -> double;

auto text(Body &body, Whole count) -> String;

auto wide(Body &body) -> String;

void put(Bytes &out, std::int64_t value, Whole count);
void put(Bytes &out, std::string_view text);
void put(Bytes &out, const Bytes &bytes);
void real(Bytes &out, double value);
void wide(Bytes &out, const String &text);

void counted(Bytes &out, const String &text, Whole by);

void fill(Bytes &out, Whole from, Whole by);

void length(Bytes &out, Whole at);

void runs(Bytes &out, const Byte *row, Whole count);

void unpacked(Body row, Byte *out, Whole count);

}  // namespace PHOTO::PSD
