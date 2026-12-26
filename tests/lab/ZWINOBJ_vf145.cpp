// Differential test: ZWINOBJ_vf145 (0x004BBEF0) against the original code, with a mock vtable that logs the packed array by value.
//
// Slot 29 (RET 4, one stack argument = the address of the 12-byte array on the caller's stack) is a NAKED EAX pass-through mock, like the real method 0x004BA160 (early exit
// `fnstsw ax ; pop esi ; ret 4`): about a quarter of the calls return WITHOUT writing EAX (the caller's EAX comes back), a quarter write only AL, a quarter only AX, the rest
// write a full scripted EAX. The EAX the caller had at the call is the array's address in the original (`lea eax,[esp]`), so the mock logs "EAX == pointer argument" (1 for a
// correct preload) and the full 32-bit result is compared after the stack address is replaced by a tag (the two runs use different stack frames; the mock knows which kind of
// return it made, so the pass-through / AL / AX results are checked against the address it was handed and then turned into stack-independent values).
#include "lab.h"
#include "../../src/ui/ZWINOBJ_vf145.cpp"

namespace {
uint32_t g_vSeen = 0;            // the array address this run's mock was handed
uint32_t g_kind = 99;            // 0 = full write, 1 = no write, 2 = AL only, 3 = AX only
uint32_t __cdecl H29(void* self, uint32_t eaxIn, const uint32_t* v) {
    g_vSeen = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(v));
    lab::rec(29, self, v[0], v[1], v[2], eaxIn == g_vSeen ? 1u : 0u);       // the array by value, and whether EAX at the call was the array's address
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0:  g_kind = 1; return eaxIn;                                                      // bare ret: EAX untouched
        case 1:  g_kind = 2; return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);             // AL only
        case 2:  g_kind = 3; return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);           // AX only (fnstsw ax)
        default: g_kind = 0; return lab::ret32();
    }
}
__declspec(naked) void M29() {   // __thiscall, one stack argument (RET 4): calls H29(ecx, eax, arg) and returns its result in EAX
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H29
        add  esp, 12
        ret  4
    }
}
// The result with the stack address taken out: a pass-through must equal the array address, AL / AX results must keep its upper bits.
uint32_t norm(uint32_t r) {
    switch (g_kind) {
        case 1:  return r == g_vSeen ? 0xB0F0B0F0u : r;
        case 2:  return (r & 0xFFFFFF00u) == (g_vSeen & 0xFFFFFF00u) ? (0xB0F0B000u | (r & 0xFFu)) : r;
        case 3:  return (r & 0xFFFF0000u) == (g_vSeen & 0xFFFF0000u) ? (0xB0F00000u | (r & 0xFFFFu)) : r;
        default: return r;
    }
}
} // namespace

LAB_TEST(0x004BBEF0, 43, ZWINOBJ_vf145) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // EAX = the result of the vf29 call
    const Fn original = (Fn)0x004BBEF0;
    lab::MockVT vt;
    vt.set(29, (void*)&M29);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { g_kind = 99; return norm(original(self, a, b, d)); },
                  [&] { g_kind = 99; return norm(h2::impl::ZWINOBJ_vf145(self, nullptr, a, b, d)); });
    }
}
