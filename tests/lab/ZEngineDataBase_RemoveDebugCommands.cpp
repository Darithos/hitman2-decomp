// Differential test: ZEngineDataBase::RemoveDebugCommands (0x004216D0) against the original code.
// Global fixture: 0x006A8C64 (g_pSysInterface, a pointer: a mock object with a vtable whose slot 68 is mocked, or null).
// `this` is a 0x5E00-byte block whose 22 fields +0x5D2F .. +0x5D83 point at one of 8 mock command objects (slot 0 = deleting destructor mocked) or are null.
// The virtual methods are naked mocks that sometimes return their ENTRY EAX unchanged (the reimplementation must preload EAX like the original), and that
// sometimes, like a real callee could, rewrite one of the 22 fields or set g_pSysInterface to the mock object / null (proves the re-reads after each call).
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_RemoveDebugCommands.cpp"

namespace {
alignas(16) uint8_t RDC_db[0x5E00];
alignas(16) uint8_t RDC_sys[0x200];
alignas(16) uint8_t RDC_objs[8][0x40];

void RDC_Effect() {                                                 // scripted side effect of a callee (same script in both runs)
    const uint32_t e = lab::ret32();
    if ((e & 7) == 0) {                                             // 1/8: rewrite one field (null or another object)
        const unsigned f = 0x5D2F + 4 * ((e >> 3) % 22);
        lab::putp(RDC_db, f, (e & 0x800) ? nullptr : (void*)RDC_objs[(e >> 8) & 7]);
    }
    if (((e >> 12) & 7) == 0) {                                     // 1/8: g_pSysInterface <- the mock object or null (raw store: a callee's write, not the reimplementation's)
        const uint32_t v = (e & 0x8000) ? 0u : (uint32_t)(uintptr_t)RDC_sys;
        *(volatile uint32_t*)(uintptr_t)0x006A8C64 = v;
    }
}
uint32_t __cdecl RDC_H(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t arg) {
    lab::rec(id, ecxv, arg);
    RDC_Effect();
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                        // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void RDC_MSys68() {                               // __thiscall(ecx, 1 stack arg), RET 4: RDC_H(ecx, eax, 68, arg)
    __asm {
        push dword ptr [esp + 4]
        push 68
        push eax
        push ecx
        call RDC_H
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void RDC_MDtor0() {                               // command object slot 0 (scalar deleting destructor), RET 4: RDC_H(ecx, eax, 0, arg)
    __asm {
        push dword ptr [esp + 4]
        push 0
        push eax
        push ecx
        call RDC_H
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004216D0, 1075, ZEngineDataBase_RemoveDebugCommands) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // plain RET, no stack arguments; EAX compared in full (every path writes EAX)
    const Fn original = (Fn)0x004216D0;
    lab::MockVT vtSys, vtObj;
    vtSys.set(68, (void*)&RDC_MSys68);
    vtObj.set(0, (void*)&RDC_MDtor0);
    lab::Scene sc;
    sc.add(RDC_db, sizeof RDC_db);
    sc.add(RDC_sys, sizeof RDC_sys);
    for (auto& o : RDC_objs) sc.add(o, sizeof o);
    sc.globalPtr(0x006A8C64, RDC_sys, 0);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, RDC_db, sizeof RDC_db);
        lab::fill(c.rng, RDC_sys, sizeof RDC_sys);
        for (auto& o : RDC_objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, vtObj.slot); }
        lab::putp(RDC_sys, 0, vtSys.slot);
        const uint32_t mode = c.rng.below(8);                       // 0: every field null, 1: every field set, else each field null with p = 1/4
        for (unsigned f = 0x5D2F; f <= 0x5D83; f += 4) {
            const bool nul = mode == 0 ? true : mode == 1 ? false : c.rng.below(4) == 0;
            lab::putp(RDC_db, f, nul ? nullptr : (void*)RDC_objs[c.rng.below(8)]);
        }
        sc.globalPtr(0x006A8C64, c.rng.below(4) ? (void*)RDC_sys : nullptr, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(RDC_db); }, [&] { return h2::impl::ZEngineDataBase_RemoveDebugCommands(RDC_db, nullptr); });
    }
}
