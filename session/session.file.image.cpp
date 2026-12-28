// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/graphics/images/images.hpp>
#include <utility>

#include "../convert.hpp"
#include "../work.hpp"
#include "session.file.opening.hpp"
#include "session.reader.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::SESSION;
using namespace PHOTO::SESSION::FILING;
namespace HEAD = CONVERT::HEAD;

constexpr Whole LARGEST = Whole{1} << 30;
constexpr Float READ = 0.1f, DECODED = 0.7f;
constexpr Float PACE = 30'000'000.0f;

auto refused(const HEAD::Head &head) -> Answer {
  if (head.form == HEAD::NEITHER) return ALIEN;
  return PICTURE::fits({head.w, head.h}) ? DONE : LARGE;
}

void offered(
  Opening &opening, const READER::Reader &reader, const Vector<Byte> &bytes) {
  READER::Got got = reader.read(bytes, WORK::SAVES::share, progress().done);
  opening.answer = got.answer;
  opening.lost = got.lost;
  opening.picture = std::move(got.picture);
  if (opening.picture.layers.size() != 1) return;
  opening.ground = opening.picture.layers.front().facts.name.empty();
}

auto cut(const HEAD::Head &head, const Vector<Byte> &bytes) -> CONVERT::Cut {
  const auto told = [](Float done) {
    tell(::READ + done * (::DECODED - ::READ));
  };
  if (head.form == HEAD::JPEG) {
    const auto own = CONVERT::JPEG::read(bytes, WORK::SAVES::share, told);
    if (own.rgba)
      return CONVERT::cut(
        own.rgba.get(), own.size, head.turn, WORK::SAVES::share);
  }
  tell(::READ, ::DECODED, Float(head.w * head.h) / ::PACE);
  const auto image = GFX::IMAGES::decode(bytes.data(), bytes.size());
  if (image.rgba.empty()) return {};
  tell(::DECODED);
  return CONVERT::cut(
    image.rgba.data(), {image.width, image.height}, head.turn,
    WORK::SAVES::share);
}

void decoded(
  Opening &opening, const HEAD::Head &head, const Vector<Byte> &bytes) {
  CONVERT::Cut cut = ::cut(head, bytes);
  if (cut.tiles.size.w == 0) return void(opening.answer = DAMAGED);
  opening.picture = PICTURE::create(cut.tiles.size);
  opening.picture.dots = head.dots;
  opening.picture.palette = PALETTE::ramps();
  PICTURE::Layer &layer = opening.picture.layers.front();
  layer.tiles = std::move(cut.tiles);
  opening.ground = !cut.clear;
  tell(1.0f);
}

}  // namespace

void PHOTO::SESSION::FILING::christen(Opening &opening) {
  const String &name = standing().ground;
  if (opening.ground && !name.empty())
    opening.picture.layers.front().facts.name = name;
}

void PHOTO::SESSION::FILING::image(Opening &opening) {
  opening.image = true;
  Vector<Byte> bytes;
  const DISK::Answer read = DISK::read(opening.path, bytes, ::LARGEST);
  opening.answer = read == DISK::LARGE ? ALIEN : answered(read);
  if (read != DISK::DONE) return;
  const Whole told = std::min<Whole>(bytes.size(), READER::SIGNED);
  if (const auto *reader = READER::reader({bytes.data(), bytes.data() + told}))
    return ::offered(opening, *reader, bytes);
  const HEAD::Head head = HEAD::read(bytes);
  opening.answer = ::refused(head);
  if (opening.answer == DONE) ::decoded(opening, head, bytes);
}
