// SPDX-License-Identifier: AGPL-3.0-or-later
#include "disk.system.hpp"

auto PHOTO::DISK::part(
  const String &path, Whole from, Whole count, Vector<Byte> &bytes) -> Answer {
  bytes.clear();
  Handle handle = SHUT;
  if (const Answer refused = SYSTEM::open(path, SYSTEM::READING, handle))
    return refused;
  Answer answer = UNREADABLE;
  if (SYSTEM::seek(handle, from)) answer = SYSTEM::read(handle, bytes, count);
  SYSTEM::close(handle);
  return answer;
}
