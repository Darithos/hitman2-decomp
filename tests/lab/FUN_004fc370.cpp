// Differential test: FUN_004fc370 (0x004FC370) against the original code. __thiscall, no stack argument, plain RET. Global fixture 0x006A8C64 (lab::SysIf). Direct calls mocked:
// 0x00506310 (__thiscall, no stack argument; site 0x004FC371; logs ECX = this) and 0x00422260 (reads no ECX; site 0x004FC381; logs ECX = [sys]+0x98 and returns the pointer to the mock
// object `o`). `o` has a vtable with slot 8 (two stack arguments, plain mock, result dead) and slot 19 (two stack arguments, a NAKED pass-through that logs its ENTRY EAX and returns it
// unchanged / with only AL replaced / random): the original's EAX is the slot-19 target's, and the entry EAX (the vtable pointer) is part of the log, so a missing preload thunk shows.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004fc370.cpp"

namespace {
uint8_t* g_o = nullptr;
void* __fastcall M422260(void* ecx, void*) { lab::rec(0x00422260u, ecx); return g_o; }
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H19(void* ecxIn, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(19, ecxIn, a1, a2, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M19() {              // __thiscall, two stack arguments, RET 8
    __asm {
        push edx
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H19
        add  esp, 16
        pop  edx
        ret  8
    }
}
} // namespace

LAB_TEST(0x004FC370, 57, FUN_004fc370) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004FC370;
    lab::CallMocks cm;
    cm.mock(0x00506310, (void*)&lab::MockU32<0x00506310>::fn);
    cm.mock(0x00422260, (void*)&M422260);
    cm.sites({0x004FC371, 0x004FC381});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t o[0x40];
    g_o = o;
    lab::MockVT vtO;
    vtO.set(8, (void*)&lab::MockU32<8, uint32_t, uint32_t>::fn);
    vtO.set(19, (void*)&M19);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o, sizeof o);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o, sizeof o);
        sys.fill(c.rng);
        lab::putp(o, 0, vtO.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004fc370(self, nullptr); });
    }
}
