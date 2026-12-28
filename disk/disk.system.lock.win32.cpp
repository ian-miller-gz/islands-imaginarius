// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/platform/selection.hpp>

#if SR_PLATFORM == SR_WINDOWS
#include <filesystem>

#include "disk.system.hpp"
#include "disk.win32.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::DISK;

constexpr DWORD BEYOND = 0x40000000;

auto told(BOOL done) -> Answer {
  return done ? DONE : SYSTEM::answered(UNWRITABLE);
}

}  // namespace

auto PHOTO::DISK::SYSTEM::lock(Handle handle, Flag shared) -> Answer {
  OVERLAPPED place = {};
  place.OffsetHigh = ::BEYOND;
  const DWORD kind = shared ? 0 : LOCKFILE_EXCLUSIVE_LOCK;
  return ::told(
    ::LockFileEx(
      WINDOWS::native(handle), kind | LOCKFILE_FAIL_IMMEDIATELY, 0, 1, 0,
      &place));
}

auto PHOTO::DISK::SYSTEM::cut(Handle handle, Whole size) -> Answer {
  if (failing() == WRITE) return UNWRITABLE;
  FILE_END_OF_FILE_INFO end = {};
  end.EndOfFile.QuadPart = LONGLONG(size);
  return ::told(
    ::SetFileInformationByHandle(
      WINDOWS::native(handle), FileEndOfFileInfo, &end, sizeof(end)));
}

auto PHOTO::DISK::SYSTEM::sync(Handle handle) -> Answer {
  if (failing() == SYNC) return BROKEN;
  return ::told(::FlushFileBuffers(WINDOWS::native(handle)));
}

void PHOTO::DISK::SYSTEM::settle(const String &) {}

auto PHOTO::DISK::SYSTEM::spelled(const String &path) -> String {
  std::error_code refusal;
  const auto own = std::filesystem::weakly_canonical(path, refusal);
  return refusal ? path : own.string();
}

auto PHOTO::DISK::SYSTEM::allowed(const String &folder) -> Flag {
  const HANDLE entered = WINDOWS::entered(folder, FILE_ADD_FILE);
  if (entered == INVALID_HANDLE_VALUE) return false;
  ::CloseHandle(entered);
  return true;
}

auto PHOTO::DISK::SYSTEM::barred(const String &path) -> Flag {
  const DWORD marks = ::GetFileAttributesW(WINDOWS::wide(path).c_str());
  if (marks == INVALID_FILE_ATTRIBUTES) return false;
  if ((marks & FILE_ATTRIBUTE_READONLY) != 0) return true;
  const HANDLE entered = WINDOWS::entered(path, FILE_WRITE_DATA);
  if (entered != INVALID_HANDLE_VALUE) ::CloseHandle(entered);
  return entered == INVALID_HANDLE_VALUE &&
         ::GetLastError() == ERROR_ACCESS_DENIED;
}
#endif
