// Differential test: ZWINDOWS_vf194 (0x004BE120) against the original code. Lab v2: the virtual callee (slot 24 of the object at g_pSysInterface+0x1704) is a naked
// mock that, on half of the cases, returns its ENTRY EAX unchanged (the callee-EAX case) and otherwise a scripted full EAX. Global fixture: g_pSysInterface (SysIf).
// The flag byte at +0x5F2 is driven both ways; the original's entry EAX is chosen through EaxThunk (entryEax).
#include "lab.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf194.cpp"

namespace {
// The stub's stack layout: __cdecl(self, eaxIn, id); self = ECX, eaxIn = EAX at the call (the original's EAX), id = the slot.
uint32_t __cdecl HZero(void* self, uint32_t eaxIn, uint32_t id) {
    lab::rec(id, self);
    if (lab::ret32() & 1) return eaxIn;                               // returns WITHOUT writing EAX
    return lab::ret32();
}
__declspec(naked) void MZero24() {                                    // __thiscall, no stack argument, RET: HZero(ecx, eax, 24)
    __asm {
        push 24
        push eax
        push ecx
        call HZero
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x004BE120, 38, ZWINDOWS_vf194) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004BE120);
    const Fn original = th.as<Fn>();
    lab::MockVT vtObj;
    vtObj.set(24, (void*)&MZero24);
    alignas(16) uint8_t self[0x800];
    alignas(16) uint8_t objV[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objV, sizeof objV);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objV, sizeof objV);
        sys.fill(c.rng);
        lab::putp(objV, 0, vtObj.slot);
        lab::putp(sys.blk, 0x1704, objV);                             // the object the virtual call goes to
        const uint32_t pick = c.rng.below(3);
        self[0x5F2] = pick == 0 ? (uint8_t)0 : (uint8_t)(1 + c.rng.below(255));   // flag 0: the call; non-zero: the early return with AL = flag
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINDOWS_vf194(self, k); });
    }
}
