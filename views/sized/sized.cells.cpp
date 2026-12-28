// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdlib>

#include "../../views.hpp"
#include "sized.hpp"

namespace {

using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::FRAME::Frame;
using PICTURE::FRAME::Side;

constexpr STRING::Hot WIDTH = "sized.width", HEIGHT = "sized.height";
constexpr STRING::Hot LEFT = "sized.left", TOP = "sized.top";

auto placed(STRING::Hot id, Wide value, Whole side) -> NUMBER::Cell {
  const Wide far = Wide(NUMBER::reached(side, Whole(std::abs(value))));
  return {id, value, -far, far};
}

auto sided(STRING::Hot id, Whole value, Whole side) -> NUMBER::Cell {
  return {id, Wide(value), 1, Wide(NUMBER::reached(2 * side, value))};
}

}  // namespace

void PHOTO::VIEWS::SIZED::cells(GUI::Handle page) {
  const Frame now = GET::frame();
  const Wide wide = Wide(now.w), high = Wide(now.h);
  const Wide w = NUMBER::given(page, ::WIDTH, wide);
  const Wide h = NUMBER::given(page, ::HEIGHT, high);
  const Wide x = NUMBER::given(page, ::LEFT, now.x) - now.x;
  const Wide y = NUMBER::given(page, ::TOP, now.y) - now.y;
  if (w != wide || h != high) size(w, h);
  if (x != 0 || y != 0)
    stand(GET::document(), PICTURE::FRAME::pulled(GET::frame(), Side{}, x, y));
}

void PHOTO::VIEWS::SIZED::written(GUI::Handle page) {
  const Frame whole = GET::whole(GET::document()), now = GET::frame();
  NUMBER::write(page, ::sided(::WIDTH, now.w, whole.w));
  NUMBER::write(page, ::sided(::HEIGHT, now.h, whole.h));
  NUMBER::write(page, ::placed(::LEFT, now.x, whole.w));
  NUMBER::write(page, ::placed(::TOP, now.y, whole.h));
}

void PHOTO::VIEWS::SIZED::opened() {
  NUMBER::type(RAISED::GET::page(), ::WIDTH, Wide(GET::frame().w));
}
