// Differential test: ZAttachGeomToBone_Attach (0x004B2960, __thiscall, no stack argument, plain RET, entry EAX, global g_pSysInterface) against the original code.
//  * this+0x82 (byte) non-zero about half of the time: EAX = (entry EAX & ~0xFF) | byte (compared through lab::EaxThunk); this+0x83 (unaligned dword, the bone object) zero 1 time in 4: EAX = 0.
//  * 0x00424330 (site 0x004B298F, __thiscall, one argument): returns the `obj` block (a pointer that is dereferenced at +8); 0x005BE310 (site 0x004B29A1, __thiscall, one argument, RET 4) mocked.
//  * bone slot 157 (0x274, FOUR arguments, RET 0x10): NAKED pass-through mock (entry EAX = obj[8]); the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZAttachGeomToBone_Attach.cpp"

namespace {
uint32_t __cdecl fatt_H157(void* self, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(157, self, eaxIn, a, b, c2, d);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void fatt_M157() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call fatt_H157
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x004B2960, 99, ZAttachGeomToBone_Attach) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004B2960);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x005BE310, (void*)&lab::MockU32<0x005BE310, uint32_t>::fn);
    cm.sites({0x004B298F, 0x004B29A1});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT bvt;
    bvt.set(157, (void*)&fatt_M157);
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t bone[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(bone, sizeof bone);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, bone, sizeof bone);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(bone, 0, bvt.slot);
        if (c.rng.below(2) == 0) self[0x82] = 0;
        if (c.rng.below(4) == 0) lab::put32(self, 0x83, 0); else lab::putp(self, 0x83, bone);
        if (c.rng.below(2) == 0) lab::put32(self, 0x7E, 1);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAttachGeomToBone_Attach(self, k); });
    }
}
