// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>
#include <filesystem>
#include <system_error>

#include "sample.hpp"

namespace {
using namespace PHOTO;
using Walk = std::filesystem::recursive_directory_iterator;

constexpr std::array<STRING::Hot, 5> FILES = {
  "NotoSans-Bold.ttf", "DejaVuSans-Bold.ttf", "LiberationSans-Bold.ttf",
  "segoeuib.ttf", "arialbd.ttf"};

struct Sought {
  Whole rank = FILES.size();
  String path;
};

void sought(const String &folder, Sought &found) {
  std::error_code refusal;
  Walk at(
    folder, std::filesystem::directory_options::skip_permission_denied,
    refusal);
  for (; !refusal && at != Walk() && found.rank > 0; at.increment(refusal)) {
    const String name = at->path().filename().string();
    const Whole rank =
      Whole(std::ranges::find(::FILES, name) - ::FILES.begin());
    if (rank < found.rank) found = {rank, at->path().string()};
  }
}

}  // namespace

auto PHOTO::SAMPLE::face(const Vector<String> &folders) -> FONTS::Face {
  ::Sought found;
  for (const String &folder : folders) ::sought(folder, found);
  const Vector<FONTS::Face> faces =
    found.path.empty() ? Vector<FONTS::Face>{} : FONTS::names(found.path);
  return faces.empty() ? FONTS::first({}) : faces.front();
}
