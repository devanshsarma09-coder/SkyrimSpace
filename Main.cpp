// Main.cpp
#include <SKSE/SKSE.h>
#include <RE/Skyrim.h>

#include "ShipInteriorBubble.h"
#include "MovementController.h"
#include "Hooks.h"

namespace FalconBindings
{
    void InitializeDragonShip(RE::StaticFunctionTag*, RE::TESObjectREFR* a_dragon)
    {
        if (!a_dragon) {
            return;
        }

        ShipInteriorBubble::Get()->SetShip(a_dragon);

        if (auto player = RE::PlayerCharacter::GetSingleton()) {
            ShipInteriorBubble::Get()->AddInteriorRef(player);
        }
    }

    bool Register(RE::BSScript::IVirtualMachine* a_vm)
    {
        a_vm->RegisterFunction(
            "InitializeDragonShip",
            "FalconEngine",
            InitializeDragonShip
        );
        return true;
    }
}

extern "C" DLLEXPORT bool SKSEAPI SKSEPlugin_Load(const SKSE::LoadInterface* a_skse)
{
    SKSE::Init(a_skse);

    InstallHooks();

    if (auto papyrus = SKSE::GetPapyrusInterface()) {
        papyrus->Register(FalconBindings::Register);
    }

    return true;
}
