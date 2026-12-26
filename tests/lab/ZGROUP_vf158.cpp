// Differential test: ZGROUP_vf158 (0x00440430): obj = [[g_pSysInterface+0x98]+4] (lab::SysIf fixture: engine block at sys+0x98, pointer global 0x006A8C64);
// rec = obj->vf2(a1, a2, 0, 0) (vtable +0x08, 4 stack arguments, EAX = a1 at the call); null -> return 0; else this->vf156(rec, a3, a4) (+0x270) and return [rec+0x54].
//   * the vf2 mock is a NAKED pass-through (__thiscall, RET 16) that logs ECX and the four arguments and answers: 0, its ENTRY EAX (= a1 in the original), a pointer to a record, or the
//     entry EAX with the low byte replaced (a callee that wrote only AL): the record pointer is then derived from the preloaded EAX, so a reimplementation without the preload
//     dereferences a different block (log / memory / return value differ). a1 is 0 or points into one of the 256-aligned record blocks so that every such answer is a valid pointer;
//   * vf156 of this is a mock (3 stack arguments, result dead) that logs this and the arguments;
//   * the post-state of the record blocks is compared (the return value is the dword at rec+0x54).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZGROUP_vf158.cpp"

namespace {
alignas(256) uint8_t g_rec[2][0x200];
uint32_t __cdecl H2(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(2u, self, a1, a2, a3, a4);
    const uint32_t r = lab::ret32();
    switch (r & 3u) {
    case 0: return 0u;
    case 1: return eaxIn;
    case 2: return (uint32_t)(uintptr_t)(g_rec[(r >> 2) & 1] + 0x20);
    default: return eaxIn ? ((eaxIn & 0xFFFFFF00u) | (0x20u + 0x40u * ((r >> 2) & 1u))) : 0u;
    }
}
__declspec(naked) void Mock2() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call H2
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x00440430, 77, ZGROUP_vf158) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00440430;
    lab::MockVT vtSrc, vtSelf;
    vtSrc.set(2, (void*)&Mock2);
    vtSelf.set(156, (void*)&lab::MockU32<156, uint32_t, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t src[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    sc.add(g_rec[0], sizeof g_rec[0]);
    sc.add(g_rec[1], sizeof g_rec[1]);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, g_rec[0], sizeof g_rec[0]);
        lab::fill(c.rng, g_rec[1], sizeof g_rec[1]);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(src, 0, vtSrc.slot);
        lab::putp(sys.engine, 4, src);
        uint32_t a1;
        switch (c.rng.below(3)) { case 0: a1 = 0u; break; case 1: a1 = (uint32_t)(uintptr_t)(g_rec[0] + 0x20); break; default: a1 = (uint32_t)(uintptr_t)(g_rec[1] + 0x20); break; }
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZGROUP_vf158(self, nullptr, a1, a2, a3, a4); });
    }
}
