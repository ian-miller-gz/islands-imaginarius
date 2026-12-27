// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.read.hpp"
#include "journal.record.hpp"

namespace PHOTO::JOURNAL::RECORD {

auto named(Reading &reading, BYTES::Body &body) -> Flag;
auto packed(Reading &reading, BYTES::Body &body) -> Flag;
auto shaded(Reading &reading, BYTES::Body &body) -> Flag;
auto pictured(Reading &reading, BYTES::Body &body) -> Flag;
auto edited(Reading &reading, BYTES::Body &body) -> Flag;
auto walked(Reading &reading, BYTES::Body &body) -> Flag;

void ahead(Reading &reading, Whole records, const Share &share);

using Reader = Flag (*)(Reading &reading, BYTES::Body &body);

constexpr Reader READERS[KINDS] = {nullptr, named,  packed, pictured,
                                   edited,  walked, shaded};

}  // namespace PHOTO::JOURNAL::RECORD
