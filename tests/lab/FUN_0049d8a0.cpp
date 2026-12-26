// Differential test: FUN_0049d8a0 (0x0049D8A0, __thiscall, no stack argument, plain RET, entry EAX, global g_pSysInterface) against the original code.
//  * this+0x78 holds the list object (mock vtable): slot 18 (0x48) / slot 17 (0x44) (one argument = the 12-byte frame buffer; the mocks fill it), slot 20 (0x50): NAKED pass-through mock
//    (logs ECX and its entry EAX = the vtable pointer, writes the cursor (zero about 1 time in 3), returns its entry EAX / only AL replaced / random).
//  * 0x00424330 (site 0x0049D8DC, one argument) returns the object block or 0 (g_retPtrs); that object's slot 127 (one argument) is mocked.
//  * this+0x78 == 0 about 1 time in 8: the path that never writes EAX (compared through lab::EaxThunk with a random entry EAX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0049d8a0.cpp"

namespace {
uint32_t f9d_pol(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
void f9d_fill(uint32_t p) {
    uint32_t* const b = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(p));
    const uint32_t k = lab::ret32();
    b[1] = lab::ret32();
    b[2] = lab::ret32();
    b[0] = (k % 3u == 0u) ? 0u : (lab::ret32() | 1u);
}
uint32_t __fastcall f9d_Mfill(void* self, void*, uint32_t p) {
    lab::rec(17, self);
    f9d_fill(p);
    return lab::ret32();
}
uint32_t __fastcall f9d_M18(void* self, void*, uint32_t p) {
    lab::rec(18, self);
    f9d_fill(p);
    return lab::ret32();
}
uint32_t __cdecl f9d_H20(void* self, uint32_t eaxIn, uint32_t p) {
    lab::rec(20, self, eaxIn);
    f9d_fill(p);
    return f9d_pol(eaxIn);
}
__declspec(naked) void f9d_M20() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call f9d_H20
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0049D8A0, 120, FUN_0049d8a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0049D8A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0049D8DC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT lvt, ovt;
    lvt.set(17, (void*)&f9d_Mfill);
    lvt.set(18, (void*)&f9d_M18);
    lvt.set(20, (void*)&f9d_M20);
    ovt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    alignas(16) uint8_t self[0x90];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {obj, nullptr, obj};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(list, 0, lvt.slot);
        lab::putp(obj, 0, ovt.slot);
        lab::putp(self, 0x78, (c.rng.below(8) == 0) ? nullptr : (void*)list);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0049d8a0(self, k); });
    }
}
