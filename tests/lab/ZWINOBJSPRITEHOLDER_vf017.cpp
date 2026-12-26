// Differential test: ZWINOBJSPRITEHOLDER_vf017 (0x005AE3B0) against the original code (remove the iterator's element: move the tail block's last element into the hole).
//  * three blocks of 0x100 bytes in one arena (+0 prev, +4 ?, +8 used dwords, +0x10 data); this->8 = the tail block X, a1->0 = a block Y (X itself 40% of the time);
//    elem size e in 0..4, used u = e (tail empties) or e+1..e+40, perBlock c in e..40, iterator idx/dir with dir in {0, +-1, INT_MIN, INT_MAX, random} (SIGNED test) so the
//    `sub; jns` reset (a1 = *(a1->0), idx = c - e) runs; count 1 (-> 0: no copy), 2 or random; X->0 = 0 or a block.
//    A case is regenerated when the copy destination would leave the arena (the original would write wild memory); the src == dst case (fill with 0x55) is forced 1/6 of the time.
//  * vf25 (slot 25, RET 4): naked mock logging ECX, EAX at entry and the argument; returns its ENTRY EAX half of the time (callee-EAX rule: the original's EAX at the call is the new
//    tail / the diagnostic call's EAX / 0), else a random value.
//  * g_pSysCom (0x006A8C5C, pointer global; the original reads it through the .rdata constant 0x006643D0) = a mock object whose slot 9 is a naked __cdecl mock (object, string) logging
//    ECX (its vtable) and EAX (the object) and returning its entry EAX or a random value.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf017.cpp"

namespace {
uint32_t __cdecl H25(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(25, self, eaxIn, a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M25() {      // __thiscall, 1 stack arg, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H25
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl HDbg(uint32_t eaxIn, uint32_t ecxIn, uint32_t obj, uint32_t str) {
    lab::rec(0xD9u, nullptr, eaxIn, ecxIn, obj, str);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void MDbg() {     // __cdecl (object, string), ECX = vtable, EAX = object
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call HDbg
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x005AE3B0, 235, ZWINOBJSPRITEHOLDER_vf017) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005AE3B0;
    lab::MockVT vt, dvt;
    vt.set(25, (void*)&M25);
    dvt.set(9, (void*)&MDbg);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t it[0x10];
    alignas(16) uint8_t arena[0x400];
    alignas(16) uint8_t dbg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(it, sizeof it);
    sc.add(arena, sizeof arena);
    sc.add(dbg, sizeof dbg);
    sc.globalPtr(0x006A8C5C, dbg, 0);
    uint8_t* const B[3] = {arena + 0x40, arena + 0x140, arena + 0x240};
    auto bp = [&](int k) { return (uint32_t)(uintptr_t)B[k]; };
    static const int32_t dirs[] = {0, 1, -1, INT32_MIN, INT32_MAX, 3};
    for (int i = 0; i < 8000; ++i) {
        for (;;) {
            lab::fill(c.rng, self, sizeof self);
            lab::fill(c.rng, it, sizeof it);
            lab::fill(c.rng, arena, sizeof arena);
            lab::fill(c.rng, dbg, sizeof dbg);
            lab::putp(self, 0, vt.slot);
            lab::putp(dbg, 0, dvt.slot);
            const uint32_t e = (c.rng.below(8) == 0) ? 0u : 1u + c.rng.below(4);
            const int xk = (int)c.rng.below(3);
            const uint32_t X = bp(xk);
            const uint32_t u = c.rng.coin() ? e : e + 1u + c.rng.below(40);
            const uint32_t cap = e + c.rng.below(41 - e);
            const uint32_t cntSel = c.rng.below(4);
            const uint32_t count = cntSel == 0 ? 1u : cntSel == 1 ? 2u : cntSel == 2 ? c.rng.below(10) : c.rng.u32();
            for (int k = 0; k < 3; ++k) lab::put32(B[k], 0, c.rng.below(3) == 0 ? 0u : bp((int)c.rng.below(3)));
            lab::put32(B[xk], 0, c.rng.coin() ? 0u : bp((int)c.rng.below(3)));
            lab::put32(B[xk], 8, u);
            const uint32_t Y = c.rng.below(5) < 2 ? X : bp((int)c.rng.below(3));
            const int32_t dir = (c.rng.below(4) == 0) ? (int32_t)c.rng.u32() : dirs[c.rng.below(6)];
            uint32_t idx = c.rng.below(e + 41);
            const bool fill = c.rng.below(6) == 0;
            if (fill) idx = dir > 0 ? u : u - e;
            lab::put32(self, 0x08, X);
            lab::put32(self, 0x10, cap);
            lab::put32(self, 0x14, count);
            lab::put32(self, 0x18, e);
            lab::put32(it, 0, fill ? X : Y);
            lab::put32(it, 4, idx);
            lab::put32(it, 8, (uint32_t)dir);
            // where the copy goes (the original's arithmetic)
            uint32_t fb = fill ? X : Y;
            int32_t fi = (int32_t)idx;
            if (dir > 0) {
                fi = (int32_t)(idx - e);
                if (fi < 0) {
                    fi = (int32_t)(cap - e);
                    fb = lab::get32((void*)(uintptr_t)fb, 0);
                }
            }
            if (count - 1u == 0u) break;
            if (fb != 0 && fi >= 0 && fi <= 40) break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, it); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf017(self, nullptr, it); });
    }
}
