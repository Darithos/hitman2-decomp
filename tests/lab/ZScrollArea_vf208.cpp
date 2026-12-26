// Differential test: ZScrollArea_vf208 (0x004C2180) against the original code. Global fixture: g_pSysInterface (sysif.h) with +0x170C -> M (mock manager, vtable slot 34, one arg).
// `this` has slot 170 (0x2A8, no args) returning one of two mock objects (so the receiver of the slot-197 call is a loaded pointer) and slot 197 of those objects is a NAKED EAX pass-through
// (returns a full EAX, only AL, or the entry EAX unchanged = the object pointer) so the full-EAX comparison fails unless ECX/EAX/EDX are preloaded like the original. The slot-34 mock sometimes
// changes this+0xA8 (the original re-reads it for the slot-197 call but not for the slot-34 call). Exits: +0xA8 == 0 (EAX = 0) and the long path.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZScrollArea_vf208.cpp"

namespace {
uint8_t* s_self = nullptr;
uint8_t* s_o1 = nullptr;
uint8_t* s_o2 = nullptr;
uint32_t __fastcall M34(void* self, void*, uint32_t t) {
    lab::rec(34, self, t);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(s_self, 0xA8, lab::ret32());                              // changed behind the caller's back
    return lab::ret32();
}
uint32_t __fastcall M170(void* self, void*) {
    lab::rec(170, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>((lab::ret32() & 1) ? s_o2 : s_o1));
}
uint32_t __cdecl H197(void* self, uint32_t eaxIn, uint32_t edxIn, uint32_t arg) {
    lab::rec(197, self, arg, edxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                      // writes nothing: the original's EAX = o
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);             // only AL
        default: return lab::ret32();
    }
}
__declspec(naked) void M197() {                                                    // __thiscall(ecx, 1 stack arg), RET 4: H197(ecx, eax, edx, arg)
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H197
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x004C2180, 70, ZScrollArea_vf208) {
    typedef uint32_t(__thiscall * Fn)(void*);                                       // EAX = 0 or the slot-197 result (or its entry EAX)
    const Fn original = (Fn)0x004C2180;
    lab::MockVT tvt, mvt, o1vt, o2vt;
    tvt.set(170, (void*)&M170);
    mvt.set(34, (void*)&M34);
    o1vt.set(197, (void*)&M197);
    o2vt.set(197, (void*)&M197);
    alignas(16) uint8_t self[0xD0];
    alignas(16) uint8_t mgr[0x40];
    alignas(16) uint8_t o1[0x40];
    alignas(16) uint8_t o2[0x40];
    s_self = self; s_o1 = o1; s_o2 = o2;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        sys.fill(c.rng);
        lab::putp(self, 0, tvt.slot);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(o1, 0, o1vt.slot);
        lab::putp(o2, 0, o2vt.slot);
        lab::putp(sys.blk, 0x170C, mgr);
        if (c.rng.below(4) == 0) lab::put32(self, 0xA8, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZScrollArea_vf208(self, nullptr); });
    }
}
