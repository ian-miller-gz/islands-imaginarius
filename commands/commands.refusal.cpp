// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "commands.hpp"

using namespace PHOTO::PICTURE;
namespace DOCUMENTS = PHOTO::SESSION::DOCUMENTS;

auto PHOTO::COMMANDS::refusal(Whole document) -> String {
  if (document == 0) return "no picture";
  if (!DOCUMENTS::ready(document)) return "a piece is landing";
  if (DOCUMENTS::free(document)) return {};
  const Picture &picture = DOCUMENTS::GET::picture(document);
  const Bar bar = barred(picture, picture.aimed);
  const STRING::Hot why = bar.made     ? " has no pixels of its own"
                          : bar.hidden ? " hidden"
                                       : " locked";
  return layer(picture, bar.layer).facts.name + why;
}
