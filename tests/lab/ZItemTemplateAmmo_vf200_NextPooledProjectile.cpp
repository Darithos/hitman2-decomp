// Differential test: ZItemTemplateAmmo_vf200_NextPooledProjectile (0x00478810) against the original code (plain RET, EAX = the pooled object or 0).
// Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): only +0x98 (the engine block, ECX of both direct calls; its +0xAD8 is the configuration dword passed to vf106) is read.
// Mocks:
//  * 0x00424310 (__thiscall, 1 arg): scripted reference. 0x00424330 (__thiscall, 1 arg): always the block `res` (the original dereferences it unchecked); res+8 -> `flg` (flags dword at +0x3C,
//    random: bit 10 drives the vf12 call), res has a vtable with slot 12 (0x30, no stack arg).
//  * this vtable slot 198 (0x318, NO stack arg, plain RET): NAKED, logs its entry EAX (the original has EAX = idx there) and sometimes returns it unchanged (only drivable for idx == 0, otherwise the
//    original would dereference a small number), else 0 or the prototype block.
//  * prototype vtable slot 106 (0x1A8, SEVEN stack args, RET 28): NAKED, logs all 7 arguments and its entry EAX (= the prototype pointer), sometimes returns it unchanged.
// Paths driven: pool[idx] != 0 (no creation), creation with proto == 0, creation with a prototype; the ring wrap (idx + 1 == count) and not; vf12 call and not.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/ZItemTemplateAmmo_vf200_NextPooledProjectile.cpp"

namespace {
constexpr unsigned kIdx = 0xA0, kPool = 0x98, kCnt = 0x9C, kSlot = 198;
void* s_res = nullptr;
void* s_proto = nullptr;

uint32_t __cdecl HSlot(void* self, uint32_t eaxIn) {
    lab::rec(kSlot, self, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn == 0 ? eaxIn : 0u;
        case 1: return 0u;
        default: return (uint32_t)(uintptr_t)s_proto;
    }
}
__declspec(naked) void MSlot() {            // __thiscall, no stack arguments, plain RET; EAX passes through
    __asm {
        push eax
        push ecx
        call HSlot
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H106(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    lab::rec(106, self, eaxIn, a1, a2, a3, a4, a5, a6, a7);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void M106() {             // __thiscall, seven stack arguments, RET 28; EAX passes through
    __asm {
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push eax
        push ecx
        call H106
        add  esp, 36
        ret  28
    }
}
uint32_t __fastcall M330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    return (uint32_t)(uintptr_t)s_res;
}
}

LAB_TEST(0x00478810, 200, ZItemTemplateAmmo_vf200_NextPooledProjectile) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00478810;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&M330);
    cm.sites({0x0047886B, 0x004788B6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t pool[16 * 4];
    alignas(16) uint8_t proto[0x40];
    alignas(16) uint8_t res[0x40];
    alignas(16) uint8_t flg[0x80];
    lab::MockVT svt, pvt, rvt;
    svt.set(kSlot, (void*)&MSlot);
    pvt.set(106, (void*)&M106);
    rvt.set(12, (void*)&lab::MockU32<12>::fn);
    s_res = res;
    s_proto = proto;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    sc.add(proto, sizeof proto);
    sc.add(res, sizeof res);
    sc.add(flg, sizeof flg);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::fill(c.rng, proto, sizeof proto);
        lab::fill(c.rng, res, sizeof res);
        lab::fill(c.rng, flg, sizeof flg);
        sys.fill(c.rng);
        lab::putp(self, 0, svt.slot);
        lab::putp(proto, 0, pvt.slot);
        lab::putp(res, 0, rvt.slot);
        lab::putp(res, 8, flg);
        const uint32_t idx = (c.rng.below(4) == 0) ? 0u : c.rng.below(16);
        lab::putp(self, kPool, pool);
        lab::put32(self, kIdx, idx);
        const uint32_t k = c.rng.below(3);
        lab::put32(self, kCnt, k == 0 ? idx + 1 : (k == 1 ? c.rng.below(20) : c.rng.u32()));
        if (c.rng.below(2) == 0) lab::put32(pool, idx * 4, 0);                 // empty slot: creation path
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZItemTemplateAmmo_vf200_NextPooledProjectile(self, nullptr); });
    }
}
