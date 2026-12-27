// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../session.hpp"
#include "views.own.hpp"
#include "views.own.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Float PLAIN = 1000.0f;
Flag suited = false;

void widened(OWN::Kept &kept, Float times) {
  for (Whole field = 0; field < kept.sheet->fields.size(); ++field) {
    const SHEET::Field &one = kept.sheet->fields[field];
    if (one.role != SHEET::SIZE) continue;
    Float &size = kept.values[SHEET::place(*kept.sheet, field, 0, kept.values)];
    if (size == one.resting) size = std::min(size * times, one.most);
  }
}

const Flag filed = SESSION::DOCUMENTS::offer(
  {.name = "tips", .opened = [](Whole document) {
     const auto &[w, h] = SESSION::DOCUMENTS::GET::picture(document).size;
     OWN::suit(std::max(w, h));
   }});

}  // namespace

void PHOTO::VIEWS::OWN::suit(Whole longest) {
  const Float times = std::round(Float(longest) / ::PLAIN);
  if (::suited || times <= 1.0f) return;
  ::suited = true;
  for (Kept &one : kept()) ::widened(one, times);
}
