// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../psd.hpp"
#include "session.reader.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;

auto answered(PSD::Fault fault) -> FILING::Answer {
  switch (fault) {
    case PSD::GOOD:
      return FILING::DONE;
    case PSD::LARGE:
      return FILING::LARGE;
    case PSD::STRANGE:
      return FILING::ALIEN;
    default:
      return FILING::DAMAGED;
  }
}

auto taken(
  const Vector<Byte> &file, const WORK::Share &share,
  THREADS::Shared<Float> &done) -> READER::Got {
  PSD::Read read =
    PSD::read(file, share, [&done](Float way) { done.store(way); });
  return {::answered(read.fault), std::move(read.picture), read.lost};
}

const Flag filed =
  READER::offer({.name = "psd", .owns = PSD::owns, .read = ::taken});

}  // namespace
