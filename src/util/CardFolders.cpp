#include "CardFolders.h"

#include <HalStorage.h>
#include <Logging.h>

namespace card_folders {
namespace {
constexpr const char* STANDARD[] = {"/Books", "/Manga", "/sleep", "/fonts", "/dictionaries", "/screenshots"};

void ensureFolder(const char* path) {
  if (Storage.exists(path)) return;
  if (Storage.mkdir(path)) {
    LOG_INF("CARD", "Created %s", path);
  } else {
    LOG_ERR("CARD", "Could not create %s", path);
  }
}
}  // namespace

void ensure() {
  for (const char* path : STANDARD) ensureFolder(path);
}

}  // namespace card_folders
