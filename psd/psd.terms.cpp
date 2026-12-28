// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.terms.hpp"

#include <string_view>

namespace {
using namespace PHOTO::PSD;

constexpr Whole NUMBER = 4, VERSION = 16, DEEPEST = 16;

struct Found {
  Terms terms;
  Words words;
};

auto key(Body &body) -> String {
  const Whole count = whole(body, ::NUMBER);
  return text(body, count == 0 ? ::NUMBER : count);
}

void described(Body &body, const String &path, Whole deep, Found &found);

auto passed(Body &body, const String &kind) -> Flag {
  if (kind == "TEXT") return static_cast<void>(wide(body)), true;
  if (kind == "type" || kind == "GlbC")
    return static_cast<void>(wide(body)), ::key(body), true;
  if (kind != "tdta" && kind != "alis" && kind != "Pth ") return false;
  static_cast<void>(part(body, whole(body, ::NUMBER)));
  return true;
}

void valued(Body &body, const String &path, Whole deep, Found &found) {
  const String kind = text(body, ::NUMBER);
  if (kind == "Objc" || kind == "GlbO")
    return ::described(body, path + "/", deep + 1, found);
  if (kind == "VlLs") {
    const Whole count = whole(body, ::NUMBER);
    if (deep >= ::DEEPEST) return refuse(body);
    for (Whole at = 0; at < count && body.good; ++at)
      ::valued(body, path + "/" + std::to_string(at), deep + 1, found);
  } else if (kind == "UntF" || kind == "doub") {
    if (kind == "UntF") static_cast<void>(raw(body, ::NUMBER));
    found.terms[path] = real(body);
  } else if (kind == "long" || kind == "comp") {
    found.terms[path] = double(integer(body, kind == "long" ? ::NUMBER : 8));
  } else if (kind == "bool") {
    found.terms[path] = double(whole(body, 1));
  } else if (kind == "enum") {
    static_cast<void>(::key(body));
    found.words[path] = ::key(body);
  } else if (!::passed(body, kind)) {
    refuse(body);
  }
}

void described(Body &body, const String &path, Whole deep, Found &found) {
  if (deep >= ::DEEPEST) return refuse(body);
  static_cast<void>(wide(body));
  static_cast<void>(::key(body));
  const Whole count = whole(body, ::NUMBER);
  for (Whole at = 0; at < count && body.good; ++at) {
    const String own = path + ::key(body);
    ::valued(body, own, deep, found);
  }
}

auto found(Body body) -> Found {
  Found found;
  if (whole(body, ::NUMBER) != ::VERSION) return found;
  ::described(body, "", 0, found);
  return body.good ? found : Found{};
}

}  // namespace

auto PHOTO::PSD::terms(Body body) -> Terms { return ::found(body).terms; }

auto PHOTO::PSD::words(Body body) -> Words { return ::found(body).words; }

auto PHOTO::PSD::number(const Terms &terms, const String &path) -> double {
  const auto found = terms.find(path);
  return found == terms.end() ? 0 : found->second;
}
