// Differential test: FUN_005be230 (0x005BE230) against the original code. __thiscall, no stack arguments (plain RET); EAX = dword [this+0x3C] / 0 / the vf23 result: all 32 bits compared. Readable C++ reimplementation.
// Object graph: this -> [+0x50] A -> [+0x54] B -> [+8] q -> {[+0x54] s0 (or null), [+0x50] q2 -> [+0x54] s2}; the walk nodes N[0..3] (vtable slots 115 (+0x1CC, 1 arg), 188 (+0x2F0), 189 (+0x2F4), 9 (+0x24: the next node, null
// after N[3] or at random), 192 (+0x300, 1 arg)) each point at a flag object ([node+0xC] -> flags dword at +0x23: bit 0x100000 decides which start node the walk uses). The 0x4000 path: 0x005BEA80 (mocked at 0x005BE2CD,
// thiscall no args), then the system interface fixture (sys+0x98 engine, engine+4 the holder object) with slot 23 (+0x5C, 1 arg: the word [this+0x5C]) returning a record (field +0x18 cleared) or null.
// Not driven: [this+0x50] == 0 and [A+0x54] == 0 (both fault in the original).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005be230.cpp"

namespace {
alignas(16) uint8_t Tbe_self[0x80], Tbe_A[0x80], Tbe_B[0x80], Tbe_q[0x80], Tbe_q2[0x80], Tbe_N[4][0x40], Tbe_F[4][0x40], Tbe_hold[0x20], Tbe_res[0x40];
lab::MockVT Tbe_nvt, Tbe_hvt;
int Tbe_idx(const void* p) { for (int k = 0; k < 4; ++k) if (p == Tbe_N[k]) return k; return 9; }
uint32_t __fastcall Tbe_M115(void* self, void*, uint32_t a) { lab::rec(115u, self, a); const uint32_t r = lab::ret32(); return (r % 3 != 0) ? (r | 1u) : (r & ~0xFFu); }
uint32_t __fastcall Tbe_M188(void* self, void*) { lab::rec(188u, self); const uint32_t r = lab::ret32(); return (r % 3 == 0) ? (r | 1u) : (r & ~0xFFu); }
uint32_t __fastcall Tbe_M189(void* self, void*) { lab::rec(189u, self); const uint32_t r = lab::ret32(); return (r % 3 == 0) ? (r | 1u) : (r & ~0xFFu); }
uint32_t __fastcall Tbe_M192(void* self, void*, void* a) { lab::rec(192u, self, a); return lab::ret32(); }
uint32_t __fastcall Tbe_M9(void* self, void*) {
    lab::rec(9u, self);
    const int k = Tbe_idx(self);
    return (k < 3 && lab::ret32() % 4 != 0) ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tbe_N[k + 1])) : 0u;
}
uint32_t __fastcall Tbe_M5bea80(void* self, void*) { lab::rec(0x005BEA80u, self); return lab::ret32(); }
uint32_t __fastcall Tbe_M23(void* self, void*, uint32_t a) {
    lab::rec(23u, self, a);
    return (lab::ret32() % 4 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Tbe_res));
}
} // namespace

LAB_TEST(0x005BE230, 210, FUN_005be230) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BE230;
    lab::CallMocks cm;
    cm.mock(0x005BEA80, (void*)&Tbe_M5bea80);
    cm.sites({0x005BE2CD});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tbe_nvt.set(115, (void*)&Tbe_M115);
    Tbe_nvt.set(188, (void*)&Tbe_M188);
    Tbe_nvt.set(189, (void*)&Tbe_M189);
    Tbe_nvt.set(192, (void*)&Tbe_M192);
    Tbe_nvt.set(9, (void*)&Tbe_M9);
    Tbe_hvt.set(23, (void*)&Tbe_M23);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(Tbe_self, sizeof Tbe_self);
    sc.add(Tbe_A, sizeof Tbe_A);
    sc.add(Tbe_B, sizeof Tbe_B);
    sc.add(Tbe_q, sizeof Tbe_q);
    sc.add(Tbe_q2, sizeof Tbe_q2);
    for (auto& n : Tbe_N) sc.add(n, sizeof n);
    for (auto& f : Tbe_F) sc.add(f, sizeof f);
    sc.add(Tbe_hold, sizeof Tbe_hold);
    sc.add(Tbe_res, sizeof Tbe_res);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, Tbe_self, sizeof Tbe_self);
        lab::fill(c.rng, Tbe_A, sizeof Tbe_A);
        lab::fill(c.rng, Tbe_B, sizeof Tbe_B);
        lab::fill(c.rng, Tbe_q, sizeof Tbe_q);
        lab::fill(c.rng, Tbe_q2, sizeof Tbe_q2);
        for (int k = 0; k < 4; ++k) {
            lab::fill(c.rng, Tbe_N[k], sizeof Tbe_N[k]);
            lab::fill(c.rng, Tbe_F[k], sizeof Tbe_F[k]);
            lab::putp(Tbe_N[k], 0, Tbe_nvt.slot);
            lab::putp(Tbe_N[k], 0xC, Tbe_F[k]);
        }
        lab::fill(c.rng, Tbe_hold, sizeof Tbe_hold);
        lab::fill(c.rng, Tbe_res, sizeof Tbe_res);
        lab::putp(Tbe_hold, 0, Tbe_hvt.slot);
        sys.fill(c.rng);
        lab::putp(sys.engine, 4, Tbe_hold);
        lab::putp(Tbe_self, 0x50, Tbe_A);
        lab::putp(Tbe_A, 0x54, Tbe_B);
        lab::putp(Tbe_B, 0x8, Tbe_q);
        lab::putp(Tbe_q, 0x54, c.rng.below(3) == 0 ? nullptr : (void*)Tbe_N[c.rng.below(4)]);
        lab::putp(Tbe_q, 0x50, c.rng.below(4) == 0 ? nullptr : (void*)Tbe_q2);
        lab::putp(Tbe_q2, 0x54, c.rng.below(4) == 0 ? nullptr : (void*)Tbe_N[c.rng.below(4)]);
        Tbe_self[0x3C] = c.rng.below(3) == 0 ? 0 : static_cast<uint8_t>(1 + c.rng.below(255));
        if (c.rng.below(2)) Tbe_self[0x3D] |= 0x40; else Tbe_self[0x3D] &= ~0x40;
        if (c.rng.below(4) == 0) { Tbe_self[0x5C] = 0; Tbe_self[0x5D] = 0; }
        for (auto& f : Tbe_F) { if (c.rng.below(2)) f[0x25] |= 0x10; else f[0x25] &= ~0x10; }          // bit 0x100000 of the dword at +0x23
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tbe_self); }, [&] { return h2::impl::FUN_005be230(Tbe_self, nullptr); });
    }
}
