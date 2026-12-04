#include <cstdint>
#include <mod/amlmod.h>
#include <mod/logger.h>

#if !defined(AML32)
#error "RAGE Physics Ragdoll is ARM32-only. Build with APP_ABI=armeabi-v7a."
#endif

MYMOD(net.hesta.ragephysicsragdoll, RAGE Physics Ragdoll, 0.1.0, hesta-lang)
NEEDGAME(com.rockstargames.gtasa)

BEGIN_DEPLIST()
    ADD_DEPENDENCY_VER(net.rusjj.aml, 1.3.0)
END_DEPLIST()

namespace
{
    uintptr_t gGameBase = 0;
    uintptr_t gGameSize = 0;
}

ON_MOD_PRELOAD()
{
    logger->SetTag("RAGE Physics Ragdoll");
    logger->Info("PRELOAD: AML reached the mod; ARM32 build confirmed.");
}

ON_MOD_LOAD()
{
    logger->SetTag("RAGE Physics Ragdoll");

    gGameBase = aml->GetLib("libGTASA.so");
    if (!gGameBase)
    {
        logger->Error("LOAD_FAILED: libGTASA.so was not found.");
        return;
    }

    gGameSize = aml->GetLibLength("libGTASA.so");

    logger->Info("LOAD_OK: GTA library base=0x%08X size=0x%08X",
                 static_cast<unsigned int>(gGameBase),
                 static_cast<unsigned int>(gGameSize));

    logger->Info("TARGET: GTA SA Android 2.00 / ARM32 / AML >= 1.3.0");
    logger->Info("SAFE_MODE: no gameplay hooks or memory patches are installed.");
}

ON_ALL_MODS_LOAD()
{
    logger->Info("ALL_MODS_LOADED: diagnostic stage initialized; awaiting runtime validation.");
}

ON_MOD_UNLOAD()
{
    // Stage 0 installs no hooks and allocates no persistent game resources.
    gGameBase = 0;
    gGameSize = 0;
}
