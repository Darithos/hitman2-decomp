// Differential test: ZEngineDataBase_CreateSoundGraph (0x00420110) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x189C holds a pointer to a mock
// sound object (or 0: the plain `ret` path, EAX = sys). Slot 37 (`jmp [edx+0x94]`, no stack arguments, RET 0) of the sound object's vtable is a NAKED pass-through that logs ECX and returns,
// half of the time, its ENTRY EAX unchanged; the entry EAX is `sys` (mov eax,[0x006A8C64] stays in EAX at the jump), so the reimplementation only matches when it preloads EAX = sys.
// Two vtables alternate (EDX differs). The full 32-bit EAX is compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_CreateSoundGraph.cpp"

namespace {
uint32_t __cdecl H37(void* ecxv, uint32_t eaxIn) {
    lab::rec(37u, ecxv);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock37() {            // __thiscall, no stack arguments, RET 0
    __asm {
        push eax
        push ecx
        call H37
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00420110, 24, ZEngineDataBase_CreateSoundGraph) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00420110;
    lab::MockVT vtA, vtB;
    vtA.set(37, (void*)&Mock37);
    vtB.set(37, (void*)&Mock37);
    lab::SysIf sys;
    alignas(16) uint8_t snd[0x40];
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(snd, sizeof snd);
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, snd, sizeof snd);
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(snd, 0, (i & 1) ? vtA.slot : vtB.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) ? (const void*)snd : nullptr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZEngineDataBase_CreateSoundGraph(self, nullptr); });
    }
}
