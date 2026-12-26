// Differential test: ZActor_vf339 (0x00464980) against the original code. The two virtual calls (slot 48 of this, slot 32 of the helper at g_pSysInterface+0x189C) are naked mocks that
// log ECX AND the EAX they were entered with, and that sometimes return their entry EAX unchanged (a callee that does not write EAX): the reimplementation must preload EAX like the
// original, and its return value (= the last callee's EAX, or the flags / old counter) is compared in full. Counter: 0 (the 0 -> 1 path), random non-zero, 0xFFFFFFFF; flags bit 0x800 both ways;
// helper null / non-null. Global fixture: 0x006A8C64 through tests/lab/sysif.h (helper pointer at sysif+0x189C).
#include "lab.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf339.cpp"

namespace {
uint32_t __cdecl H1(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t arg) {
    lab::rec(id, ecxv, eaxIn, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M48() {
    __asm {
        push dword ptr [esp + 4]
        push 48
        push eax
        push ecx
        call H1
        add esp, 16
        ret 4
    }
}
__declspec(naked) void M32() {
    __asm {
        push dword ptr [esp + 4]
        push 32
        push eax
        push ecx
        call H1
        add esp, 16
        ret 4
    }
}
} // namespace

LAB_TEST(0x00464980, 72, ZActor_vf339) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00464980;
    lab::MockVT vtSelf, vtHelper;
    vtSelf.set(48, (void*)&M48);
    vtHelper.set(32, (void*)&M32);
    alignas(16) uint8_t self[0x600];
    alignas(16) uint8_t owner[0x80];
    alignas(16) uint8_t helper[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sc.add(helper, sizeof helper);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        lab::fill(c.rng, helper, sizeof helper);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 8, owner);
        lab::putp(helper, 0, vtHelper.slot);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) ? (void*)helper : nullptr);
        const uint32_t pick = c.rng.below(4);
        uint32_t cnt = pick < 2 ? 0u : pick == 2 ? 0xFFFFFFFFu : c.rng.u32() | 1u;
        memcpy(self + 0x557, &cnt, 4);
        uint32_t flags = lab::get32(owner, 0x3C);
        flags = c.rng.coin() ? (flags | 0x800u) : (flags & ~0x800u);
        lab::put32(owner, 0x3C, flags);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf339(self, nullptr); });
    }
}
