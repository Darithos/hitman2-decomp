// Differential test: FUN_00410840 (0x00410840) against the original code: a __thiscall method, one stack argument (RET 4): n = [this+0xC].vf5() (call [vt+0x14], no arguments); if (index > n) return 0 (unsigned);
// elem = [this+0xC].vf12(index) (call [vt+0x30], one argument; [this+0xC] RE-READ before this call); return elem.vf8() (call [vt+0x20], no arguments, EAX = whatever the callee leaves).
//  * the vector mocks (slot 5 returns the test count g_n, slot 12 returns one of two element objects, both pop what the real targets pop: 0x005AE990 plain RET, 0x005AE180 RET 4);
//  * the slot 5 mock sometimes redirects [this+0xC] to a SECOND vector object (other call ids), so a version that does not re-read the field before the slot-12 call logs different calls;
//  * the element slot 8 mock is a NAKED EAX pass-through (like a real callee that can return without writing EAX): it logs ECX and its entry EAX (must equal the element pointer: the original loads
//    `mov ecx,eax` / EAX = elem before the call) and returns the entry EAX unchanged, with only AL replaced, or random. The full EAX is compared.
// The count/index pairs cover index < n, == n (the unsigned `jbe` boundary), > n (including 0xFFFFFFFF and n = 0).
#include "lab.h"
#include "../../src/engine/FUN_00410840.cpp"

namespace {
uint32_t g_n = 0;
uint8_t* g_self = nullptr;
lab::MockVT* g_vec2vt = nullptr;
void* g_vec2 = nullptr;
void* g_elems[2] = {nullptr, nullptr};

uint32_t __fastcall Slot5(void* self, void*) {
    lab::rec(5, self);
    if (lab::ret32() & 1u) lab::putp(g_self, 0xC, g_vec2);
    return g_n;
}
void* __fastcall Slot12(void* self, void*, uint32_t idx) {
    lab::rec(12, self, idx);
    return g_elems[lab::ret32() & 1u];
}
uint32_t __fastcall Slot5B(void* self, void*) {
    lab::rec(105, self);
    return g_n;
}
void* __fastcall Slot12B(void* self, void*, uint32_t idx) {
    lab::rec(112, self, idx);
    return g_elems[lab::ret32() & 1u];
}
uint32_t __cdecl H8(void* self, uint32_t eaxIn) {
    lab::rec(8, self);
    lab::g_env.log.push_back(eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 0u;
        default: return lab::ret32();
    }
}
__declspec(naked) void M8() { __asm { push eax
                                      push ecx
                                      call H8
                                      add  esp, 8
                                      ret } }
} // namespace

LAB_TEST(0x00410840, 45, FUN_00410840) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00410840;
    lab::MockVT vtVec, vtVec2, vtElem;
    vtVec.set(5, (void*)&Slot5);
    vtVec.set(12, (void*)&Slot12);
    vtVec2.set(5, (void*)&Slot5B);
    vtVec2.set(12, (void*)&Slot12B);
    vtElem.set(8, (void*)&M8);
    g_vec2vt = &vtVec2;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t vec[0x20];
    alignas(16) uint8_t vecB[0x20];
    alignas(16) uint8_t e0[0x20];
    alignas(16) uint8_t e1[0x20];
    g_self = self;
    g_vec2 = vecB;
    g_elems[0] = e0;
    g_elems[1] = e1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(vec, sizeof vec);
    sc.add(vecB, sizeof vecB);
    sc.add(e0, sizeof e0);
    sc.add(e1, sizeof e1);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, vec, sizeof vec);
        lab::fill(c.rng, vecB, sizeof vecB);
        lab::fill(c.rng, e0, sizeof e0);
        lab::fill(c.rng, e1, sizeof e1);
        lab::putp(vec, 0, vtVec.slot);
        lab::putp(vecB, 0, vtVec2.slot);
        lab::putp(e0, 0, vtElem.slot);
        lab::putp(e1, 0, vtElem.slot);
        lab::putp(self, 0xC, vec);
        g_n = (i % 11 == 0) ? 0u : (c.rng.u32() & 7);
        uint32_t index;
        switch (i % 6) {
            case 0: index = g_n; break;                          // == n: not above
            case 1: index = g_n + 1; break;                      // just above
            case 2: index = g_n ? g_n - 1 : 0; break;
            case 3: index = 0xFFFFFFFFu; break;                  // unsigned: huge
            case 4: index = c.rng.u32() & 15; break;
            default: index = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index); }, [&] { return h2::impl::FUN_00410840(self, nullptr, index); });
    }
}
