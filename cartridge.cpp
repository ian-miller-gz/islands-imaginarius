// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cartridge/interface.hpp>
#include <logger.hpp>

#include "cartridge.hpp"
#include "commands.hpp"
#include "session.hpp"
#include "text.hpp"
#include "views.hpp"
#include "work.hpp"

namespace PHOTO {
namespace {

constexpr STRING::Hot CATEGORY = "~/photo";

auto initialize(STRING::Hot assets) -> Status {
  if (const Status refused = PHOTO::TEXT::open(assets)) {
    LOGGER::get(CATEGORY).error("catalogue refused");
    return refused;
  }
  PHOTO::SESSION::VALUES::read();
  PHOTO::SESSION::KEPT::read();
  return PHOTO::VIEWS::open(assets);
}

void frame() {
  PHOTO::WORK::ACTS::turn();
  PHOTO::WORK::SAVES::turn();
  PHOTO::VIEWS::frame();
  PHOTO::SESSION::GUARD::turn();
  PHOTO::SESSION::VALUES::turn();
}

void close() {
  PHOTO::VIEWS::LEAVING::settle();
  PHOTO::WORK::ACTS::close();
  PHOTO::SESSION::EXPORT::close();
  PHOTO::SESSION::VALUES::close();
  PHOTO::SESSION::KEPT::finish();
  PHOTO::WORK::SAVES::leave();
  PHOTO::SESSION::GUARD::finish();
  PHOTO::VIEWS::close();
  PHOTO::WORK::CREW::close();
}

const CARTRIDGE::Interface interface = {
  .version = CARTRIDGE::VERSION,
  .manifest = "cartridges/photo/manifest.yaml",
  .initialize = initialize,
  .frame = frame,
  .close = close,
  .commands = COMMANDS::table};

}  // namespace
}  // namespace PHOTO

extern "C" auto cartridge() -> const CARTRIDGE::Interface& {
  return PHOTO::interface;
}
