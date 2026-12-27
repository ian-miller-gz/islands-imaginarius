// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../composite.hpp"
#include "../session.hpp"
#include "../work.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "count", TOLD = "count target|beneath|shown";
constexpr STRING::Hot CHANNELS[] = {"red", "green", "blue", "luminosity"};

auto shared(Whole parts, const WORK::Part &part) -> Flag {
  return WORK::CREW::run(
           parts, [&](Whole at) { static_cast<void>(part(at)); }) == parts;
}

void said(SHELL::Session &session, const RECIPE::Count &count) {
  for (Whole one = 0; one < count.channels.size(); ++one) {
    const auto [mean, deviation, median, pixels, darkest, lightest] =
      RECIPE::read(count.channels[one]);
    session.print(
      std::format(
        "{} black {} white {} mean {:.2f} deviation {:.2f} median {} pixels {}",
        ::CHANNELS[one], darkest, lightest, mean, deviation, median, pixels));
  }
}

template <Whole WHAT>
void counted(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return COMMANDS::refused(session, "no picture is open");
  PICTURE::Picture picture = DOCUMENTS::GET::picture(front);
  if (WHAT == 1) picture = COMPOSITE::beneath(picture, picture.aimed);
  RECIPE::Count count;
  static_cast<void>(COMPOSITE::counted(picture, WHAT != 0, ::shared, count));
  ::said(session, count);
}

const Flag filed = COMMANDS::offer({::NAME, "target", ::TOLD, ::counted<0>}) &&
                   COMMANDS::offer({::NAME, "beneath", ::TOLD, ::counted<1>}) &&
                   COMMANDS::offer({::NAME, "shown", ::TOLD, ::counted<2>});

}  // namespace
