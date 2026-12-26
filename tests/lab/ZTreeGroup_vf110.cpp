// Differential test: ZTreeGroup_vf110 (0x004555F0) against the original code. Direct calls (all mocked, tests/lab/callmock.h):
//   0x0043F860  __thiscall(this, stream), RET 4, result ignored
//   0x005BF8E0  __thiscall(stream), no stack args: AL = 3 in about three out of four calls (else a random byte), bits 8..31 random junk (the original compares AL only)
//   0x005C0460  __thiscall(stream, int* dest, count=1), RET 8: writes a scripted int (0, 1, 0x100, 0xFFFFFF00, 0x80000000, ... or random) into dest. dest is a STACK address
//               (one of the original's three dword locals; one of them is its own incoming argument slot), so the mock logs the value dest held BEFORE the call (must be 0:
//               the original zeroes all three before the first read) and the downstream setter arguments show which slot each read went into
//   0x005BF900  naked __thiscall(stream) mock: like the real callee, about half of the time it returns WITHOUT writing EAX fully (EAX = (entry EAX & 0xFFFFFF00) | 0xFF, the
//               `mov al,[edx]` early exit), else a full random EAX. The entry EAX the original carries into it is the vf170 setter's result (first type 3) or the FIRST
//               0x005BF8E0's result (otherwise): the full 32-bit EAX is compared, so a plain C++ call (or a lost setter / type result) makes the partial cases differ.
// Virtual calls (mock vtable at this+0): slot 115 (+0x1CC) returns AL scripted (0/1/other, bits 8..31 junk; only AL is tested); slots 186 / 185 / 170 (+0x2E8 / +0x2E4 / +0x2A8)
// take one stack dword each: its FULL value is logged, so the `setnz al` junk bits (local & 0xFFFFFF00) are compared exactly. Slot 170 (the last call before 0x005BF900) RETURNS a
// scripted full EAX (MockU32), the other two leave EAX undefined (the original overwrites it).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf110.cpp"

namespace {
uint32_t __fastcall ZTreeGroup_vf110_M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t k = lab::ret32();
    const uint32_t al = (k & 0x30u) != 0 ? 3u : ((k >> 8) & 0xFFu);     // 3 in three out of four cases, else a random byte (which can be 3 as well)
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
void __fastcall ZTreeGroup_vf110_Read(void* self, void*, uint32_t* dest, uint32_t count) {
    lab::rec(0x005C0460, self, lab::get32(dest, 0), count);
    static const uint32_t special[] = {0u, 1u, 0x100u, 0xFFFFFF00u, 0x80000000u, 0xFFu, 2u, 0x00010000u};
    const uint32_t r = lab::ret32();
    lab::put32(dest, 0, (r & 1) ? lab::ret32() : special[(r >> 1) % (sizeof special / sizeof special[0])]);
}
uint32_t __fastcall ZTreeGroup_vf110_Slot115(void* self, void*, uint32_t flags) {
    lab::rec(115, self, flags);
    const uint32_t k = lab::ret32();
    uint32_t al = 0;
    switch (k & 3) {
        case 0: al = 0; break;
        case 1: al = 1; break;
        case 2: al = (k >> 8) & 0xFFu; break;                            // any byte, also 0
        default: al = 0x80; break;
    }
    return (lab::ret32() & 0xFFFFFF00u) | al;                            // bits 8..31 junk, also when AL = 0: only `test al, al` counts
}
uint32_t __cdecl ZTreeGroup_vf110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                     // first record byte 0xFF: only AL written, the rest is the entry EAX
    return lab::ret32();
}
__declspec(naked) void ZTreeGroup_vf110_M5BF900() {   // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call ZTreeGroup_vf110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004555F0, 222, ZTreeGroup_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                     // RET 4; EAX = the 0x005BF900 result
    const Fn original = (Fn)0x004555F0;
    lab::CallMocks cm;
    cm.mock(0x0043F860, (void*)&lab::MockU32<0x0043F860, void*>::fn);
    cm.mock(0x005BF8E0, (void*)&ZTreeGroup_vf110_M5BF8E0);
    cm.mock(0x005C0460, (void*)&ZTreeGroup_vf110_Read);
    cm.mock(0x005BF900, (void*)&ZTreeGroup_vf110_M5BF900);
    cm.sites({0x004555FC, 0x00455603, 0x00455631, 0x00455638, 0x0045564A, 0x00455651, 0x00455663, 0x004556C1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&ZTreeGroup_vf110_Slot115);
    vt.set(186, (void*)&lab::MockVoid<186, uint32_t>::fn);
    vt.set(185, (void*)&lab::MockVoid<185, uint32_t>::fn);
    vt.set(170, (void*)&lab::MockU32<170, uint32_t>::fn);                // its result reaches EAX (the entry EAX of the last call)
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZTreeGroup_vf110(self, nullptr, stream); });
    }
}
