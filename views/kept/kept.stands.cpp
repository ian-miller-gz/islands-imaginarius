// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SESSION::VALUES::Row;

constexpr STRING::Hot KEYS[] = {"canvas.upper.stand", "canvas.lower.stand"};

template <Whole REGION>
auto got(Whole document) -> String {
  return VIEWPORT::written(VIEWPORTS::GET::told(REGION, document));
}

template <Whole REGION>
auto set(Whole document, const String &text) -> Flag {
  const auto read = VIEWPORT::stood(text);
  VIEWPORT::Stand stand = read.value_or(VIEWPORT::Stand{});
  stand.middle = VIEWPORT::walled(
    stand.middle, SESSION::DOCUMENTS::GET::picture(document).size);
  VIEWPORTS::stand(REGION, document, stand);
  return read.has_value();
}

template <Whole REGION>
auto offered() -> Flag {
  return SESSION::VALUES::offer(
    Row{
      .key = ::KEYS[REGION],
      .first = VIEWPORT::written(VIEWPORT::Stand{}),
      .whose = SESSION::VALUES::PICTURE,
      .get = ::got<REGION>,
      .set = ::set<REGION>});
}

const Flag filed = ::offered<SPLIT::UPPER>() && ::offered<SPLIT::LOWER>();

}  // namespace
