// Differential test: ZWINDOWS_vf204 (0x004BE1D0) against the original code. Global fixture: 0x006A8C64 (lab::SysIf). 0x00424310 is mocked (random full EAX, stored into the entry).
// 0x005E5F20 (copy of a dword: `*(uint32_t*)ecx = **(uint32_t**)(esp+4)`, RET 4) is mocked: it performs the copy and logs the copied VALUE (the stack addresses differ between the two runs); it
// sometimes swaps the vtable pointer of this for a second table (slot 205 has another log id there): the original used the vtable pointer it read BEFORE that call. Slot 205 (3 stack args, RET 0xC,
// result ignored) is a plain mock. The list object at this+0x98 has a vtable whose slot 32 (3 stack args, RET 0xC) returns one of two non-null entry blocks; the function fills the entry
// (+0, +4, +8, +0xC) and returns its pointer, so the post-state of the entry blocks and the returned pointer are compared. Arguments are random 32-bit values (the byte store takes the low byte).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf204.cpp"

namespace {
void* g_self = nullptr;
void* g_alt = nullptr;
uint32_t __fastcall M5E5F20(void* self, void*, uint32_t* p) {
    lab::rec(0x005E5F20, nullptr, *p);
    *static_cast<uint32_t*>(self) = *p;
    if (lab::ret32() % 3 == 0) lab::putp(g_self, 0, g_alt);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}
} // namespace

LAB_TEST(0x004BE1D0, 110, ZWINDOWS_vf204) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BE1D0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x005E5F20, (void*)&M5E5F20);
    cm.sites({0x004BE1E6, 0x004BE1F8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t entA[0x40];
    alignas(16) uint8_t entB[0x40];
    lab::MockVT vtA, vtB, vtList;
    vtA.set(205, (void*)&lab::MockVoid<205, uint32_t, uint32_t, uint32_t>::fn);
    vtB.set(205, (void*)&lab::MockVoid<2205, uint32_t, uint32_t, uint32_t>::fn);
    vtList.set(32, (void*)&lab::MockPtr<32, uint32_t, uint32_t, uint32_t>::fn);
    g_self = self;
    g_alt = vtB.slot;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(entA, sizeof entA);
    sc.add(entB, sizeof entB);
    sys.declare(sc);
    lab::g_retPtrs = {entA, entB};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, entA, sizeof entA);
        lab::fill(c.rng, entB, sizeof entB);
        sys.fill(c.rng);
        lab::putp(self, 0, vtA.slot);
        lab::putp(self, 0x98, vtList.slot);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); },
                  [&] { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::impl::ZWINDOWS_vf204(self, nullptr, a1, a2, a3, a4, a5))); });
    }
    lab::g_retPtrs.clear();
}
