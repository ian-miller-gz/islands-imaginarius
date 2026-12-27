// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.join.hpp"

#include <memory>

#include "../composite.hpp"
#include "../disk.hpp"
#include "../session.hpp"
#include "../work.hpp"
#include "views.foot.hpp"
#include "views.making.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace JOINING = COMPOSITE::JOIN;

constexpr STRING::Hot MERGING = "note.merging", ALTERED = "note.altered";

struct Made {
  JOINING::Work work;
  Whole layers = 0, from = 0;
  Float since = 0.0f;
};
JOIN::Told last;

void landed(Whole document, Made &made) {
  const Flag altered = JOINING::altered(made.work);
  if (DOCUMENTS::apply(document, JOINING::done(made.work)) != DOCUMENTS::LAID)
    return;
  ::last = {
    made.layers, altered, TEXTURE::GET::frame() - made.from,
    DISK::GET::clock() - made.since};
  if (altered) FOOT::note(FOOT::TOLD, ::ALTERED);
}

}  // namespace

auto PHOTO::VIEWS::JOIN::begin(Whole document, const JOINING::Answer &answer)
  -> Flag {
  if (answer.layers.empty() || !DOCUMENTS::GET::stands(document)) return false;
  const auto made = std::make_shared<Made>(
    JOINING::begin(DOCUMENTS::GET::picture(document), answer),
    answer.layers.size(), TEXTURE::GET::frame(), DISK::GET::clock());
  return MAKING::begin(
    document,
    {.note = ::MERGING,
     .large = true,
     .turn = [made] { return JOINING::turn(made->work, WORK::ACTS::share); },
     .land = [made, document] { ::landed(document, *made); }});
}

auto PHOTO::VIEWS::JOIN::GET::told() -> const Told & { return ::last; }
