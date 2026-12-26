// Differential test: ZHitmanActionPickLock_CallBack (0x00526860, __thiscall, no stack argument, plain RET) against the original code. Paths: this+0x14 == 1 (0x00526910 mocked: __thiscall, plain RET,
// logs ECX, random full result; then the byte hitman+0x1135 zero / non-zero selects the dword stored at the unaligned hitman+0x1136) and this+0x14 != 1 (virtual slot 7 = `call [eax+0x1C]`, no argument,
// a NAKED EAX pass-through mock that logs ECX and the entry EAX = the vtable pointer, and sometimes returns without writing EAX). The original's EAX is (r & 0xFFFFFF00) in every case; compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionPickLock_CallBack.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                                 // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                         // only AL written
        default: return lab::ret32();                                                          // all of EAX
    }
}
uint32_t __cdecl H0(uint32_t id, void* self, uint32_t eaxIn) { lab::rec(id, self, eaxIn); return Leak(eaxIn); }
__declspec(naked) void M7() { __asm { push eax
                                      push ecx
                                      push 7
                                      call H0
                                      add  esp, 12
                                      ret } }
} // namespace

LAB_TEST(0x00526860, 64, ZHitmanActionPickLock_CallBack) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00526860;
    lab::CallMocks cm;
    cm.mock(0x00526910, (void*)&lab::MockU32<0x00526910>::fn);
    cm.sites({0x00526869});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(7, (void*)&M7);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t hm[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hm, sizeof hm);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hm, sizeof hm);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x0C, hm);
        switch (c.rng.u32() % 4) {
            case 0: lab::put32(self, 0x14, 0u); break;
            case 1: lab::put32(self, 0x14, 2u); break;
            default: lab::put32(self, 0x14, 1u); break;
        }
        hm[0x1135] = (c.rng.u32() & 1) ? 0 : (uint8_t)(c.rng.u32() | 1);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionPickLock_CallBack(self, nullptr); });
    }
}
