// Differential test: ZWINOBJ_vf111 (0x004B9680) against the original code (copy another window object's state, deep-copy its record array and sprite table).
//  * g_pSysInterface (0x006A8C64) is the SysIf fixture; sys+0x18A0 -> pool holder P, P+0x18 -> pool object Q (vtable slot 3 = the item lookup);
//  * src->slot115 (0x1CC, RET 4) is a NAKED mock that writes only AL (zero a quarter of the time): the early return carries the entry EAX (src's vtable pointer) in bits 8..31;
//  * src->0x30 (record array) is null now and then, src->0x96 is zero two thirds of the time (the record copy path), src->0x40 (table) is null a third of the time;
//  * the table's pointer fields are D + 40*k + r (k from -2, r < 40) or random, so the signed division by 40 (imul 0x66666667) is exercised with both signs;
//  * 0x0043C870 (RET 4), 0x00614AB0/AD0/AF0 (thiscall, RET 4, return fixed blocks), 0x005C2BE0 (RET 0) and this->slot133/slot128 are mocked.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJ_vf111.cpp"

namespace {
uint8_t* g_A1 = nullptr;
uint8_t* g_A3 = nullptr;
uint8_t* g_A4 = nullptr;
uint32_t __fastcall M614AB0(void* ecxv, void*, uint32_t n) { lab::rec(0x00614AB0, ecxv, n); return (uint32_t)(uintptr_t)g_A1; }
uint32_t __fastcall M614AD0(void* ecxv, void*, uint32_t n) { lab::rec(0x00614AD0, ecxv, n); return (uint32_t)(uintptr_t)g_A3; }
uint32_t __fastcall M614AF0(void* ecxv, void*, uint32_t n) { lab::rec(0x00614AF0, ecxv, n); return (uint32_t)(uintptr_t)g_A4; }
uint32_t __cdecl H115(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(115u, ecxv, eaxIn, a);
    const uint32_t r = lab::ret32();
    return (eaxIn & 0xFFFFFF00u) | ((r & 3) == 0 ? 0u : ((r >> 8) | 1u) & 0xFFu);
}
__declspec(naked) void Mock115() {          // __thiscall, RET 4; writes only AL
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H115
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004B9680, 451, ZWINOBJ_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004B9680;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, uint32_t>::fn);
    cm.mock(0x00614AB0, (void*)&M614AB0);
    cm.mock(0x00614AD0, (void*)&M614AD0);
    cm.mock(0x00614AF0, (void*)&M614AF0);
    cm.mock(0x005C2BE0, (void*)&lab::MockU32<0x005C2BE0>::fn);
    cm.sites({0x004B9689, 0x004B9718, 0x004B9769, 0x004B9784, 0x004B9816});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt, srcVt, qVt;
    selfVt.set(133, (void*)&lab::MockU32<133>::fn);
    selfVt.set(128, (void*)&lab::MockU32<128, uint32_t, uint32_t, uint32_t>::fn);
    srcVt.set(115, (void*)&Mock115);
    qVt.set(3, (void*)&lab::MockPtr<3, uint32_t>::fn);
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t src[0xA0];
    alignas(16) uint8_t D[0x100];
    alignas(16) uint8_t T[0x40];
    alignas(16) uint8_t R[0x20];
    alignas(16) uint8_t I1[0x30];
    alignas(16) uint8_t I2[0x30];
    alignas(16) uint8_t P[0x40];
    alignas(16) uint8_t Q[0x40];
    alignas(16) uint8_t A1[0x100];
    alignas(16) uint8_t A3[0x40];
    alignas(16) uint8_t A4[0x40];
    g_A1 = A1;
    g_A3 = A3;
    g_A4 = A4;
    lab::g_retPtrs = {I1, I2};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(D, sizeof D);
    sc.add(T, sizeof T);
    sc.add(R, sizeof R);
    sc.add(I1, sizeof I1);
    sc.add(I2, sizeof I2);
    sc.add(P, sizeof P);
    sc.add(Q, sizeof Q);
    sc.add(A1, sizeof A1);
    sc.add(A3, sizeof A3);
    sc.add(A4, sizeof A4);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, D, sizeof D);
        lab::fill(c.rng, T, sizeof T);
        lab::fill(c.rng, R, sizeof R);
        lab::fill(c.rng, I1, sizeof I1);
        lab::fill(c.rng, I2, sizeof I2);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, Q, sizeof Q);
        lab::fill(c.rng, A1, sizeof A1);
        lab::fill(c.rng, A3, sizeof A3);
        lab::fill(c.rng, A4, sizeof A4);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x18A0, P);
        lab::putp(P, 0x18, Q);
        lab::putp(Q, 0, qVt.slot);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(src, 0, srcVt.slot);
        lab::put32(self, 0x34, c.rng.below(4));
        lab::put32(src, 0x38, c.rng.below(4));
        lab::putp(src, 0x30, c.rng.below(4) == 0 ? nullptr : D);
        src[0x96] = (c.rng.below(3) == 0) ? (uint8_t)(1 + c.rng.below(255)) : 0;
        lab::putp(src, 0x40, c.rng.below(3) == 0 ? nullptr : T);
        lab::putp(src, 0x3C, R);
        for (int k = 0; k < 3; ++k) {
            if (c.rng.below(3) != 0) lab::put32(T, 8 * k + 4, (uint32_t)(uintptr_t)D + (uint32_t)((int)c.rng.below(8) - 2) * 40u + c.rng.below(40));
        }
        const uint32_t sentinel = c.rng.below(8);
        if (sentinel == 0) lab::put32(src, 0x38, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::ZWINOBJ_vf111(self, nullptr, src); });
    }
}
