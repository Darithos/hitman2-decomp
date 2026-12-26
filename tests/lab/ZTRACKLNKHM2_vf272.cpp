// Differential test: ZTRACKLNKHM2_vf272 (0x0050C270) against the original code (a 10-entry jump table on the record's type byte; flags from vf115's AL and the low byte of a2; the full EAX of vf130 tested).
//   this's mock vtable: slot 115 (RET 4, argument 0x80200014 logged) returns a random EAX whose AL is 0 half of the time, with junk above AL; slot 130 (RET 4: the chosen constant is logged) is a NAKED
//   pass-through returning its ENTRY EAX (this's vtable pointer, non-zero) half of the time, else a random value that is 0 half of the time; it also flips rec[1] half of the time (the original re-reads it
//   after the call). a3 is an object with a mock slot 196 (RET 0) or 0. The record's type byte covers 0..9 (every table entry) and > 9; rec[1] and a2's low byte are zero / non-zero in every combination.
//   Compared: full EAX (one of the 20-odd constants / 0), the call log, all blocks.
#include "lab.h"
#include "../../src/engine/ZTRACKLNKHM2_vf272.cpp"

namespace {
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_rec[0x20];
alignas(16) uint8_t g_obj[0x40];
lab::MockVT g_vtSelf, g_vtObj;

uint32_t __fastcall S115(void* self, void*, uint32_t a1) {
    lab::rec(115u, self, a1);
    const uint32_t r = lab::ret32();
    return (lab::ret32() & 0xFFFFFF00u) | ((r & 1) ? (1u + (r >> 8) % 255u) : 0u);
}
uint32_t __cdecl H130(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(130u, self, a1);
    const uint32_t r = lab::ret32();
    if (r & 4) g_rec[1] = (uint8_t)(r >> 8);
    if (r & 1) return eaxIn;
    return (r & 2) ? 0u : lab::ret32() | 1u;
}
__declspec(naked) void Mock130() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H130
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0050C270, 400, ZTRACKLNKHM2_vf272) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0050C270;
    g_vtSelf.set(115, (void*)&S115);
    g_vtSelf.set(130, (void*)&Mock130);
    g_vtObj.set(196, (void*)&lab::MockU32<196>::fn);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_rec, sizeof g_rec);
    sc.add(g_obj, sizeof g_obj);
    for (int i = 0; i < 16000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_rec, sizeof g_rec);
        lab::fill(c.rng, g_obj, sizeof g_obj);
        lab::putp(g_self, 0, g_vtSelf.slot);
        lab::putp(g_obj, 0, g_vtObj.slot);
        g_rec[0] = (c.rng.below(5) == 0) ? (uint8_t)(10 + c.rng.below(246)) : (uint8_t)c.rng.below(10);
        g_rec[1] = (c.rng.u32() & 1) ? (uint8_t)(1 + c.rng.below(255)) : 0;
        const uint32_t a2 = (c.rng.u32() & 1) ? (c.rng.u32() | 1u) : (c.rng.u32() & ~0xFFu);
        const uint32_t a3 = (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)g_obj;
        const uint32_t a1 = (uint32_t)(uintptr_t)g_rec;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1, a2, a3); }, [&] { return h2::impl::ZTRACKLNKHM2_vf272(g_self, nullptr, a1, a2, a3); });
    }
}
