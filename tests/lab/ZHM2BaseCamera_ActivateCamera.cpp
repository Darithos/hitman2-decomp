// Differential test: ZHM2BaseCamera_ActivateCamera (0x004EA050). __thiscall(cc), RET 4. 0x005208C0 (GetHitmanCamera: no argument, plain RET, ECX ignored; site 0x004EA05A) returns a random reference,
// 0x00424330 (GeomRefToPtr, __thiscall, one stack argument, RET 4; site 0x004EA06B) returns the fake geom `ov` (never null: the original dereferences it unchecked, page 0 cannot be mapped, so the
// null path is not driven), slot 115 of the geom (one stack argument = 0x00400424; the original tests only AL: the mock sets AL to 0/1 half and half with random upper bytes) decides whether
// this is stored at ov+0x192, 0x004C4BA0 (__thiscall, one stack argument, RET 4; site 0x004EA092) is mocked, and slot 22 of this's vtable (one stack argument = 0x10) is a NAKED pass-through mock
// that logs ECX, the argument and the entry EAX (the vtable pointer) and returns the entry EAX unchanged / only AL replaced / random. cc is stored at this+0x86. EAX is compared in full.
// g_pSysInterface (0x006A8C64) is a pointer fixture (lab::SysIf).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2BaseCamera_ActivateCamera.cpp"

namespace {
alignas(16) uint8_t g_ov[0x1C0];
static uint32_t __cdecl a050_GetCam() { lab::rec(0x005208C0, nullptr); return lab::ret32(); }
void* __fastcall a050_Lookup(void* self, void*, uint32_t id) {
    lab::rec(0x00424330, self, id);
    (void)lab::ret32();
    return static_cast<void*>(g_ov);
}
uint32_t __cdecl a050_H22(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(22, ecxIn, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void a050_M22() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           call a050_H22
                                           add  esp, 12
                                           ret  4 } }
} // namespace

LAB_TEST(0x004EA050, 91, ZHM2BaseCamera_ActivateCamera) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EA050;
    lab::CallMocks cm;
    cm.mock(0x005208C0, (void*)&a050_GetCam);
    cm.mock(0x00424330, (void*)&a050_Lookup);
    cm.mock(0x004C4BA0, (void*)&lab::MockU32<0x004C4BA0, uint32_t>::fn);
    cm.sites({0x004EA05A, 0x004EA06B, 0x004EA092});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT ovt, tvt;
    ovt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    tvt.set(22, (void*)&a050_M22);
    alignas(16) uint8_t self[0x240];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_ov, sizeof g_ov);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_ov, sizeof g_ov);
        sys.fill(c.rng);
        lab::putp(g_ov, 0, ovt.slot);
        lab::putp(self, 0, tvt.slot);
        void* const cc = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cc); }, [&] { return h2::impl::ZHM2BaseCamera_ActivateCamera(self, nullptr, cc); });
    }
}
