// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <system_error>
#include <tuple>

#include "type.fonts.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;
using Path = std::filesystem::path;
using Walk = std::filesystem::recursive_directory_iterator;

constexpr int DEEP = 8;
constexpr Whole USUAL = 5;

auto served(const Path &path) -> Flag {
  const String ending = lowered(path.extension().string());
  return ending == ".ttf" || ending == ".otf" || ending == ".ttc" ||
         ending == ".otc";
}

void gather(
  const String &folder, const std::function<Flag()> &halted,
  Vector<Face> &faces) {
  using std::filesystem::directory_options;
  std::error_code refusal;
  Walk at(
    folder,
    directory_options::follow_directory_symlink |
      directory_options::skip_permission_denied,
    refusal);
  for (; !refusal && at != Walk() && !halted(); at.increment(refusal)) {
    if (at.depth() >= ::DEEP) at.disable_recursion_pending();
    if (!::served(at->path())) continue;
    for (Face &face : names(at->path().generic_string()))
      if (face.family.front() != '.') faces.push_back(std::move(face));
  }
}

auto order(const Face &face) {
  const Whole strange =
    face.breadth > ::USUAL ? face.breadth - ::USUAL : ::USUAL - face.breadth;
  return std::tuple(
    lowered(face.family), face.family, strange, face.weight, face.slanted,
    face.style);
}

}  // namespace

auto PHOTO::FONTS::folders(const String &home) -> Vector<String> {
  return {"/usr/share/fonts",
          "/usr/local/share/fonts",
          home + "/.local/share/fonts",
          home + "/.fonts",
          "C:/Windows/Fonts",
          home + "/AppData/Local/Microsoft/Windows/Fonts"};
}

auto PHOTO::FONTS::folders() -> const Vector<String> & {
  static const Vector<String> all = [] {
    for (const STRING::Hot name : {"HOME", "USERPROFILE"})
      if (const STRING::Hot home = std::getenv(name)) return folders(home);
    return folders("");
  }();
  return all;
}

auto PHOTO::FONTS::walked(
  const Vector<String> &folders, const std::function<Flag()> &halted) -> Book {
  Book book;
  for (const String &folder : folders) ::gather(folder, halted, book.faces);
  std::ranges::stable_sort(book.faces, {}, ::order);
  Vector<Face> single;
  for (Face &face : book.faces) {
    const Flag met = std::ranges::any_of(single, [&](const Face &one) {
      return one.family == face.family && one.style == face.style;
    });
    if (!met) single.push_back(std::move(face));
  }
  book.faces = std::move(single);
  book.whole = !halted();
  return book;
}
