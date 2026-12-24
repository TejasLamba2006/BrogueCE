#include "Rogue.h"
#include "GlobalsBase.h"
#include "Globals.h"
#include "platform.h"
#include <assert.h>

static void check_seed(uint64_t seed, short depth) {
  rogue.playbackMode = false;
  rogue.playbackPaused = false;
  rogue.playbackFastForward = false;
  rogue.mode = GAME_MODE_NORMAL;
  rogue.hideSeed = false;
  rogue.displayStealthRangeMode = false;
  rogue.trueColorMode = false;
  gameVariant = VARIANT_BROGUE;
  initializeGameVariant();
  initializeRogue(seed);

  for (rogue.depthLevel = 1; rogue.depthLevel <= depth; rogue.depthLevel++) {
    boolean foundLever = false;
    startLevel(rogue.depthLevel == 1 ? 1 : rogue.depthLevel - 1, 1);

    for (int x = 1; x < DCOLS - 1; x++) {
      for (int y = 1; y < DROWS - 1; y++) {
        if (pmap[x][y].layers[DUNGEON] == WALL_LEVER_HIDDEN) {
          boolean accessible = false;
          foundLever = true;
          for (int dir = 0; dir < 4; dir++) {
            short nx = x + nbDirs[dir][0];
            short ny = y + nbDirs[dir][1];
            if (!cellHasTerrainFlag((pos){nx, ny}, T_PATHING_BLOCKER)) {
              accessible = true;
              break;
            }
          }
          if (rogue.depthLevel == depth) {
            assert(accessible);
          }
        }
      }
    }

    if (rogue.depthLevel == depth) {
      assert(foundLever);
    }
  }

  freeEverything();
}

int main(void) {
  currentConsole = nullConsole;

  check_seed(411762472, 11);
  return 0;
}
