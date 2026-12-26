// Differential test: FUN_00596c10 (0x00596C10, save method: __thiscall, one stack argument = the stream, RET 4; EAX = (last call's EAX & 0xFFFFFF00) | 1) against the original code.
//  * 0x0042BE80 (x2) and 0x0042C0B0 are __thiscall callees on the STREAM (ECX = stream), one stack argument, RET 4: MockU32 (logs ECX and the argument; the result is random, it is what the next call's EAX
//    is entered with);
//  * 0x005968E0 (sub-object save, RET 4, writes only AL): NAKED pass-through mock that logs its entry EAX, ECX and the argument and returns the entry EAX unchanged / with only AL replaced / random,
//    so a missing EAX preload in the reimplementation shows up in the log and in the full EAX;
//  * [this+0x18] is re-read after the first call (the mock cannot change it, the original's load order is exercised through the random object).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00596c10.cpp"

namespace {
uint32_t __cdecl MH(uint32_t id, void* ecxIn, uint32_t eaxIn, uint32_t arg) {
    lab::rec(id, ecxIn, arg, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M5968E0() { __asm { push dword ptr [esp + 4]
                                          push ecx
                                          push eax
                                          push 0x005968E0
                                          call MH
                                          add  esp, 16
                                          ret  4 } }
} // namespace

LAB_TEST(0x00596C10, 57, FUN_00596c10) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00596C10;
    lab::CallMocks cm;
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, void*>::fn);
    cm.mock(0x0042C0B0, (void*)&lab::MockU32<0x0042C0B0, uint32_t>::fn);
    cm.mock(0x005968E0, (void*)&M5968E0);
    cm.sites({0x00596C1E, 0x00596C29, 0x00596C34, 0x00596C3D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00596c10(self, nullptr, stream); });
    }
}
