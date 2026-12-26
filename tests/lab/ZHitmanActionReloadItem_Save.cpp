// Differential test: ZHitmanActionReloadItem_Save (0x005254D0, __thiscall, one argument, RET 4) against the original code. 0x004857F0 (__thiscall, one stack argument, RET 4) is mocked as a direct callee;
// the stream's virtual slot 4 (`call [eax+0x10]` with the pointer this+0x2C and the count 0x31, the callee pops 8 bytes) is a NAKED EAX pass-through mock: it logs ECX, both arguments AND the entry EAX,
// and sometimes returns without writing EAX / writes only AL, so a reimplementation without the preload (EAX = the stream's vtable pointer at the call) fails on the log and the full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZHitmanActionReloadItem_Save.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;                                                                 // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                         // only AL written
        default: return lab::ret32();                                                          // all of EAX
    }
}
uint32_t __cdecl H2(uint32_t id, void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(id, self, a, b, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M4() {                       // __thiscall, two stack arguments (RET 8)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        push 4
        call H2
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x005254D0, 32, ZHitmanActionReloadItem_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005254D0;
    lab::CallMocks cm;
    cm.mock(0x004857F0, (void*)&lab::MockU32<0x004857F0, uint32_t>::fn);
    cm.sites({0x005254D9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(4, (void*)&M4);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHitmanActionReloadItem_Save(self, nullptr, stream); });
    }
}
