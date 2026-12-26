// Differential test: FUN_005add80 (0x005ADD80): __thiscall, no stack argument, plain RET. Stores vtable 0x0065EF70, then releases the buffer at this+4:
//   * this+4 == 0: returns WITHOUT writing EAX (the caller's EAX comes back): the original runs through lab::EaxThunk with a random entry EAX (entryEax).
//   * allocator global (0x006A8C58, reached through the .rdata cell 0x006643CC) non-null: virtual call slot 3 (`call [edx+0xC]`, __thiscall, 1 stack argument, RET 4) with EAX = the
//     allocator at the call. Mock: a naked pass-through that logs its ECX, entry EAX and argument and returns its entry EAX about half of the time (so the preload thunk is checked).
//   * allocator global null: `call 0x005A0D12` (CRT free, __cdecl, 1 argument, site 0x005ADDA1) with EAX = 0 at the call; a naked cdecl pass-through mock as above.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005add80.cpp"

namespace {
uint32_t __cdecl HV(void* ecxv, uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x005ADD8Cu, ecxv, eaxIn, arg);
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void MV() {                // __thiscall, 1 stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HV
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl HF(uint32_t eaxIn, uint32_t arg) {
    lab::rec(0x005A0D12u, nullptr, eaxIn, arg);
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void MF() {                // __cdecl, 1 argument, plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call HF
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005ADD80, 40, FUN_005add80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005ADD80);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(3, (void*)&MV);
    lab::CallMocks cm;
    cm.mock(0x005A0D12, (void*)&MF);
    cm.sites({0x005ADDA1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20], alloc[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C58, alloc, sizeof alloc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(alloc, 0, vt.slot);
        if (c.rng.below(5) == 0) lab::put32(self, 4, 0);
        sc.globalPtr(0x006A8C58, c.rng.below(3) ? (void*)alloc : nullptr, 0);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005add80(self, k); });
    }
}
