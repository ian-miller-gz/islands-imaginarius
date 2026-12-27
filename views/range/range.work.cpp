// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "range.hpp"

namespace {
using namespace PHOTO;
using VIEWS::RANGE::trial;
namespace LIKE = TOOLS::RANGE;

struct Made {
  PICTURE::Selection cover;
  Flag bare = false;
};

void turned(
  Made &made, const PICTURE::Picture &picture, const LIKE::Rule &rule) {
  PICTURE::Cover cover = LIKE::covered(picture, rule, WORK::ACTS::share);
  if (picture.selection) cover = PICTURE::both(cover, *picture.selection);
  made.bare = !PICTURE::selection(cover);
  made.cover = std::make_shared<const PICTURE::Cover>(std::move(cover));
}

}  // namespace

auto PHOTO::VIEWS::RANGE::job(const Trial &now) -> WORK::Job {
  const auto made = std::make_shared<Made>();
  const auto ours = [number = now.number] { return trial().number == number; };
  return {
    .turn =
      [made, picture = now.read, rule = now.asked] {
        ::turned(*made, *picture, rule);
        return true;
      },
    .land =
      [made, ours, rule = now.asked] {
        if (!ours()) return;
        trial().works = false;
        trial().made = rule;
        trial().bare = made->bare;
        trial().after = made->cover;
      },
    .drop =
      [ours] {
        if (ours()) trial().works = false;
      }};
}
