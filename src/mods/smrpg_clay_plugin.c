#include "mod_runtime.h"
#include "recomp_launcher.h"
#include <string.h>
static int enabled;
static int strength = 75;
int smrpg_clay_enabled(void) { return enabled; }
int smrpg_clay_strength(void) { return strength; }
static void clay_reset(void) { enabled = 0; strength = 75; }
static void clay_activate(void) {
  enabled = 1;
  const RecompLauncherCModProvider *provider = snes_mod_runtime_launcher_provider_c();
  if (!provider || !provider->feature_option_get) return;
  RecompLauncherCModOption option;
  for (int i=0;i<16;++i) {
    memset(&option,0,sizeof(option));
    if (!provider->feature_option_get(provider->ctx,
        "super-mario-rpg.enhancement.clay", "clay", i, &option)) break;
    if (strcmp(option.id,"strength")==0)
      strength = strcmp(option.value,"soft")==0 ? 40 :
                 strcmp(option.value,"strong")==0 ? 100 : 75;
  }
}
SNES_MOD_CONSTRUCTOR(smrpg_register_clay_plugin) {
  (void)snes_mod_register_reset_callback(clay_reset);
  (void)snes_mod_register_activation_plugin("super-mario-rpg.clay",clay_activate);
}
