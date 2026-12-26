// Differential test: FUN_004b8450 (0x004B8450) against the original code. __thiscall(this, stream), RET 4. Mocks: 0x0042BDE0 (__thiscall on the stream, ONE stack argument, RET 4) at
// 0x004B8464: logs ECX and the pointer, returns a full random EAX (the EAX the original has when it makes the virtual call); virtual slot 9 of `this` (no stack argument): a NAKED
// pass-through that logs ECX and its entry EAX and sometimes returns the entry EAX unchanged (so the reimplementation must preload EAX like the original); 0x004B83F0 (__thiscall,
// ONE stack argument, RET 4) at 0x004B8473: logs ECX and the argument, returns a full random EAX. EAX = (that & ~0xFF) | 1 and the post-state (flag 0x40 cleared) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004b8450.cpp"

namespace {
uint32_t __cdecl H9(void* self, uint32_t eaxIn) {
    lab::rec(9, self, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MSlot9() {           // __thiscall, no stack argument, RET 0
    __asm {
        push eax
        push ecx
        call H9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004B8450, 46, FUN_004b8450) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B8450;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, uint32_t>::fn);
    cm.mock(0x004B83F0, (void*)&lab::MockU32<0x004B83F0, uint32_t>::fn);
    cm.sites({0x004B8464, 0x004B8473});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&MSlot9);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004b8450(self, nullptr, stream); });
    }
}
