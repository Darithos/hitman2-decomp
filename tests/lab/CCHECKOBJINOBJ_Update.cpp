// Differential test: CCHECKOBJINOBJ_Update (0x004C5540) against the original code. __thiscall, no stack argument, plain RET. 0x004C5480 (Check, thiscall plain RET; result AL) and
// 0x00424330 (GeomRefToPtr, thiscall RET 4) are mocked; slot 70 of the geometry block's vtable (3 stack arguments, RET 12) is a NAKED mock that logs ECX, the arguments and the entry EAX
// and sometimes returns without writing EAX / writes only AL, so a missing preload thunk shows up. Paths: flag equal (early return, EAX = Check's), null geom, flag set / clear.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CCHECKOBJINOBJ_Update.cpp"

namespace {
uint32_t srh_5540_Partial(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl srh_5540_H(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(70, self, a, b, d, eaxIn);
    return srh_5540_Partial(eaxIn);
}
__declspec(naked) void srh_5540_M70() { __asm { push dword ptr [esp + 12]
                                                push dword ptr [esp + 12]
                                                push dword ptr [esp + 12]
                                                push ecx
                                                push eax
                                                call srh_5540_H
                                                add  esp, 20
                                                ret  12 } }
uint32_t __fastcall srh_5540_Check(void* self, void* /*edx*/) {
    lab::rec(0x004C5480, self);
    const uint32_t r = lab::ret32();
    const uint32_t keep = lab::ret32();
    switch (keep & 3) {
        case 0: return r & 0xFFFFFF00u;
        case 1: return (r & 0xFFFFFF00u) | 1u;
        case 2: return (r & 0xFFFFFF00u) | static_cast<const uint8_t*>(self)[0x72];      // equals the stored flag
        default: return r;
    }
}
} // namespace

LAB_TEST(0x004C5540, 88, CCHECKOBJINOBJ_Update) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C5540;
    lab::CallMocks cm;
    cm.mock(0x004C5480, (void*)&srh_5540_Check);                         // thiscall, no stack argument: full random EAX with a steered low byte
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004C5544, 0x004C5560});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT gvt;
    gvt.set(70, (void*)&srh_5540_M70);
    lab::g_retPtrs.clear();
    lab::g_retPtrs.push_back(geom);
    lab::g_retPtrs.push_back(nullptr);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geom, sizeof geom);
        lab::putp(geom, 0, gvt.slot);
        sys.fill(c.rng);
        if (c.rng.below(3) != 0) self[0x72] = static_cast<uint8_t>(c.rng.below(2));    // the stored flag is mostly 0 or 1
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CCHECKOBJINOBJ_Update(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
