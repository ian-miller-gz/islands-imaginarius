// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace KEPT = SESSION::FILING;

constexpr STRING::Hot GAP = " ";
constexpr Whole PATH = 2;
auto joined(const Vector<String> &said, Whole first, Whole last) -> String {
  String path;
  for (Whole at = first; at < last; ++at)
    path += (at == first ? "" : ::GAP) + said[at];
  return path;
}

void opened(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() <= ::PATH)
    return COMMANDS::refused(session, "file open <path>");
  KEPT::open(::joined(said, ::PATH, said.size()));
}

void saved(SHELL::Session &session) {
  const Whole front = DOCUMENTS::GET::front();
  const Vector<String> &said = session.arguments;
  const String given = ::joined(said, ::PATH, said.size());
  const String path = given.empty() ? KEPT::GET::path(front) : given;
  if (front == 0) return COMMANDS::refused(session, "no picture");
  if (path.empty()) return COMMANDS::refused(session, "file save <path>");
  KEPT::save(front, path, false);
}

const Flag offered =
  COMMANDS::offer({"file", "open", "Opens a file", ::opened}) &&
  COMMANDS::offer({"file", "save", "Saves the picture", ::saved}) &&
  COMMANDS::offer({"file", "close", "Closes the picture", [](SHELL::Session &) {
                     LEAVING::close(DOCUMENTS::GET::front());
                   }});

}  // namespace
