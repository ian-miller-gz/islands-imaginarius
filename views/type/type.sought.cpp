// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "type.sought.hpp"

namespace {
auto lowered(String text) -> String {
  for (Char &sign : text)
    if (sign >= 'A' && sign <= 'Z') sign = Char(sign - 'A' + 'a');
  return text;
}
}  // namespace

auto PHOTO::VIEWS::TYPING::sought(
  const Vector<String> &families, const String &text) -> Vector<String> {
  const String wanted = ::lowered(STRING::trim(text));
  Vector<String> found, later;
  for (const String &one : families) {
    const Whole at = ::lowered(one).find(wanted);
    if (at == 0) found.push_back(one);
    if (at != 0 && at != String::npos) later.push_back(one);
  }
  found.insert(found.end(), later.begin(), later.end());
  return found;
}
