// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "layers.order.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::STACK::Way;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace NATIVE = INPUT::KEYS;

template <Way WAY>
auto acted() -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (front != 0) LAYERS::move(front, WAY);
  return front != 0;
}

template <Way WAY>
auto offered(STRING::Hot act, const KEYS::Chord &chord) -> Flag {
  return HEARING::offer(
    HEARING::Act{
      {.area = LAYERS::AREA, .act = act, .chord = chord, .repeats = true},
      ::acted<WAY>,
      true});
}

const Flag filed =
  ::offered<PICTURE::STACK::FORWARD>(
    LAYERS::RISE, {.code = ']', .control = true}) &&
  ::offered<PICTURE::STACK::FORWARD>(
    LAYERS::RISE, {.action = NATIVE::PRIOR, .control = true}) &&
  ::offered<PICTURE::STACK::BACKWARD>(
    LAYERS::SINK, {.code = '[', .control = true}) &&
  ::offered<PICTURE::STACK::BACKWARD>(
    LAYERS::SINK, {.action = NATIVE::NEXT, .control = true}) &&
  ::offered<PICTURE::STACK::FRONT>(
    LAYERS::TOP, {.action = NATIVE::PRIOR, .control = true, .shift = true}) &&
  ::offered<PICTURE::STACK::BACK>(
    LAYERS::BOTTOM, {.action = NATIVE::NEXT, .control = true, .shift = true});

}  // namespace
