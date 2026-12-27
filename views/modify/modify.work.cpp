// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "modify.hpp"

auto PHOTO::VIEWS::MODIFY::job(const Trial &now) -> WORK::Job {
  struct Made {
    PICTURE::Cover cover;
    Flag bare = false;
  };
  const auto made = std::make_shared<Made>();
  const auto ours = [number = now.number] { return trial().number == number; };
  return {
    .turn =
      [made, before = now.before, act = now.act, by = now.asked] {
        made->cover = EDGE::modified(*before, act, by, WORK::ACTS::share);
        made->bare = PICTURE::box(made->cover).to.x == 0;
        return true;
      },
    .land =
      [made, ours, by = now.asked] {
        if (!ours()) return;
        trial().works = false;
        trial().made = by;
        trial().bare = made->bare;
        trial().after =
          std::make_shared<const PICTURE::Cover>(std::move(made->cover));
      },
    .drop =
      [ours] {
        if (ours()) trial().works = false;
      }};
}
