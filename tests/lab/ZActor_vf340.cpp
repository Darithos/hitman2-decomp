// Differential test: ZActor_vf340 (0x004649D0) against the original code. Entered through lab::EaxThunk with a random EAX (the counter != 0 path returns the caller's EAX untouched).
// The virtual call of the helper (slot 33, naked mock logging ECX and its entry EAX, sometimes returning that EAX unchanged) proves the EAX preload (= g_pSysInterface); slot 48 of this is
// an ordinary mock (its result is overwritten). Counter: 1 (the 1 -> 0 path), 0 (wraps to 0xFFFFFFFF), random; flags bit 0x800 both ways; helper null / non-null.
// Global fixture: 0x006A8C64 through tests/lab/sysif.h (helper pointer at sysif+0x189C).
#include "lab.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/player/ZActor_vf340.cpp"

namespace {
uint32_t __cdecl H1(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t arg) {
    lab::rec(id, ecxv, eaxIn, arg);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M33() {
    __asm {
        push dword ptr [esp + 4]
        push 33
        push eax
        push ecx
        call H1
        add esp, 16
        ret 4
    }
}
} // namespace

LAB_TEST(0x004649D0, 60, ZActor_vf340) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004649D0);
    const Fn original = th.as<Fn>();
    lab::MockVT vtSelf, vtHelper;
    vtSelf.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtHelper.set(33, (void*)&M33);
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
        uint32_t cnt = pick < 2 ? 1u : pick == 2 ? 0u : c.rng.u32();
        memcpy(self + 0x557, &cnt, 4);
        uint32_t flags = lab::get32(owner, 0x3C);
        flags = c.rng.coin() ? (flags | 0x800u) : (flags & ~0x800u);
        lab::put32(owner, 0x3C, flags);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf340(self, k); });
    }
}
