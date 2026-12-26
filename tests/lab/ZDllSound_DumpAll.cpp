// Differential test: ZDllSound_DumpAll (0x005EEAE0, __thiscall, no stack argument, plain RET) against the original code. this+0x4A04 -> property block blk, blk[0] = offset of the record rec;
// six calls through slot 100 (0x190) of the object's vtable, three stack arguments each (value, value, constant string address). The slot is a NAKED pass-through mock (pops 12 like the PS2
// twin's three-argument shape says): it logs this and the arguments and returns its entry EAX / entry EAX with only AL replaced / random; the function's EAX is the result of the LAST call, so
// a missing EAX preload fails. The block is re-randomised per case, the record offset varies (rec inside blk, 0x20 .. 0x60).
#include "lab.h"
#include "../../src/engine/ZDllSound_DumpAll.cpp"

namespace {
uint32_t __cdecl kDump_H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(100, self, a, b, c);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void kDump_M() { __asm { push dword ptr [esp + 12]
                                          push dword ptr [esp + 12]
                                          push dword ptr [esp + 12]
                                          push ecx
                                          push eax
                                          call kDump_H
                                          add  esp, 20
                                          ret  12 } }
} // namespace

LAB_TEST(0x005EEAE0, 156, ZDllSound_DumpAll) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005EEAE0;
    alignas(16) uint8_t self[0x4B00];
    alignas(16) uint8_t blk[0x100];
    lab::MockVT vt;
    vt.set(100, (void*)&kDump_M);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk, sizeof blk);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x4A04, blk);
        lab::put32(blk, 0, 0x20 + 4 * c.rng.below(11));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::ZDllSound_DumpAll(self, nullptr); });
    }
}
