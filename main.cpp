#include <cstdint>
#include <mod/amlmod.h>
#include <mod/logger.h>

#if defined(__aarch64__)
#define RAGDOLL_ARCH_NAME "ARM64"
#elif defined(__arm__)
#define RAGDOLL_ARCH_NAME "ARM32"
#else
#error "Unsupported ABI: build for arm64-v8a or armeabi-v7a."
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
    logger->Info("PRELOAD: AML reached the mod; compiled ABI=%s.", RAGDOLL_ARCH_NAME);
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

    logger->Info("LOAD_OK: GTA library base=0x%llX size=0x%llX",
                 static_cast<unsigned long long>(gGameBase),
                 static_cast<unsigned long long>(gGameSize));

    logger->Info("TARGET: GTA SA Android 2.00 / %s / AML >= 1.3.0", RAGDOLL_ARCH_NAME);
    logger->Info("SAFE_MODE: no gameplay hooks or memory patches are installed.");
}

ON_ALL_MODS_LOAD()
{
    logger->Info("ALL_MODS_LOADED: diagnostic bootstrap initialized; awaiting target-binary validation.");
}

ON_MOD_UNLOAD()
{
    // No hooks or persistent game resources are installed in this bootstrap stage.
    gGameBase = 0;
    gGameSize = 0;
}
