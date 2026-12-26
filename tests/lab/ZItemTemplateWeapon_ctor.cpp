// Differential test: ZItemTemplateWeapon_ctor (0x00474C60) against the original code. Mocked: the base constructor 0x004729F0 (thiscall, RET 12; overwrites the WHOLE 0x12C-byte object with
// scripted dwords so the set of bytes the constructor writes and the store order show up), 0x005C2BE0 (thiscall, no args; writes 0x24 scripted bytes at this+0xF3), the allocator 0x004DFA10
// (cdecl; null about half the time, else a pointer to a prepared block), 0x005ADE50 (thiscall, 2 args, random result stored in the object) and 0x004206E0 (thiscall, 4 args, random result of which
// the low word is stored). g_pSysInterface (0x006A8C64) is the standard SysIf fixture: the receiver of 0x004206E0 is [sys+0x98]. EAX = this (two objects: EAX follows ECX).
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemTemplateWeapon_ctor.cpp"

namespace {
alignas(16) uint8_t g_blk[2][0x20];

uint32_t __fastcall MockBase(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x004729F0, self, a, b, c);
    for (size_t k = 0; k < 0x12C; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MockXform(void* self, void*) {
    lab::rec(0x005C2BE0, self);
    for (size_t k = 0; k < 0x24; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl MockAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (uint32_t)(uintptr_t)g_blk[(r >> 1) & 1] : 0u;
}
} // namespace

LAB_TEST(0x00474C60, 539, ZItemTemplateWeapon_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00474C60;
    lab::CallMocks cm;
    cm.mock(0x004729F0, (void*)&MockBase);
    cm.mock(0x005C2BE0, (void*)&MockXform);
    cm.mock(0x004DFA10, (void*)&MockAlloc);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00474C8F, 0x00474CB8, 0x00474CEE, 0x00474D08, 0x00474D53, 0x00474D6D, 0x00474DE9, 0x00474E0E, 0x00474E33, 0x00474E5A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::SysIf sys;
    alignas(16) uint8_t obj[2][0x140];                                     // 0x12C-byte object + guard bytes nobody may touch
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.add(g_blk[0], sizeof g_blk[0]);
    sc.add(g_blk[1], sizeof g_blk[1]);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        lab::fill(c.rng, g_blk[0], sizeof g_blk[0]);
        lab::fill(c.rng, g_blk[1], sizeof g_blk[1]);
        sys.fill(c.rng);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::ZItemTemplateWeapon_ctor(self, nullptr, a0, a1, a2); });
    }
}
