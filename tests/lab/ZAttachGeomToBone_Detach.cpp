// Differential test: ZAttachGeomToBone_Detach (0x004B29D0) against the original code. __thiscall, no stack argument, plain RET; the caller's EAX matters on the early path (entryEax via lab::EaxThunk).
// g_pSysInterface (lab::SysIf) -> +0x98 helper. Direct callee 0x00424330 (__thiscall, one stack arg; the mock returns a pointer to a test block `node`, whose dword +8 is dereferenced; site 0x004B29FE).
// The attached object (dword this+0x83, unaligned) is a test block with a mock vtable: slot 158 (0x278/4, two stack args) is a NAKED pass-through mock that sometimes returns its entry EAX
// unchanged / only AL replaced, so the preload thunk of the reimplementation is needed. Paths: flag byte 0 / attached pointer 0 / full path.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZAttachGeomToBone_Detach.cpp"

namespace {
alignas(16) uint8_t zagd_node[0x40];
void* __fastcall zagd_M424330(void* self, void*, uint32_t a) {
    lab::rec(0x00424330, self, a);
    return zagd_node;
}
uint32_t __cdecl zagd_H(uint32_t eaxIn, void* ecxIn, uint32_t a1, uint32_t a2) {
    lab::rec(158, ecxIn, a1, a2, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void zagd_M158() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call zagd_H
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x004B29D0, 75, ZAttachGeomToBone_Detach) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004B29D0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&zagd_M424330);
    cm.sites({0x004B29FE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT ovt;
    ovt.set(158, (void*)&zagd_M158);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(zagd_node, sizeof zagd_node);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, zagd_node, sizeof zagd_node);
        sys.fill(c.rng);
        lab::putp(obj, 0, ovt.slot);
        const unsigned mode = c.rng.below(4);
        if (mode == 0) self[0x82] = 0;                                  // flag clear: early path, entry EAX returned (AL = 0)
        else {
            if (self[0x82] == 0) self[0x82] = 1 + static_cast<uint8_t>(c.rng.below(255));
            if (mode == 1) lab::put32(self, 0x83, 0);                   // no attached object
            else lab::putp(self, 0x83, obj);
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAttachGeomToBone_Detach(self, k); });
    }
}
