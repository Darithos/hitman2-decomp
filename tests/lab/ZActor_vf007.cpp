// Differential test: ZActor_vf007 (0x004645E0) against the original code. Lab v2: the direct call 0x004808E0 is mocked (tests/lab/callmock.h).
// EAX is compared in full (the result of the last virtual call: vf353 -> 0, or vf354 whose AL-only result keeps the upper 24 bits of the EAX it was entered with: the
// original enters it with the vtable pointer, so the result is (vtable & 0xFFFFFF00) | 1). vf375 receives (this & 0xFFFFFF00) | flag: the mock logs that dword
// and the byte state of this+0x54B at call time (the original clears it BEFORE the call).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf007.cpp"

namespace {
uint8_t* g_self = nullptr;
// 0x004808E0 (ZLNKWHANDS_vf007): result ignored by the caller; sometimes rewrites this+0x54B (the original reads it AFTER this call)
void __fastcall M4808E0(void* self, void*) {
    lab::rec(0x004808E0, self);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(g_self, 0x54B, (r & 4) ? 0u : lab::ret32());
}
void __fastcall Slot375(void* self, void*, uint32_t arg) { lab::rec(375, self, arg, lab::get32(self, 0x54B)); }
// vf354 (0x00465680) really is `mov al,[esp+4] ; mov [ecx+0x5A8],al ; ret 4`: it writes only AL, so the upper 24 bits of its result are the EAX it was ENTERED with (the
// original enters it with the vtable pointer). This naked mock does exactly that (and logs this + the argument).
void __cdecl H354(void* self, uint32_t arg) { lab::rec(354, self, arg); }
__declspec(naked) void Slot354() {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        push ecx
        call H354
        add  esp, 8
        pop  ecx
        pop  eax
        mov  al, byte ptr [esp + 4]
        mov  byte ptr [ecx + 0x5A8], al
        ret  4
    }
}
} // namespace

LAB_TEST(0x004645E0, 78, ZActor_vf007) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004645E0;
    lab::MockVT vt;
    vt.set(375, (void*)&Slot375);                                                // 0x5dc: (flag dword)
    vt.set(353, (void*)&lab::MockZ<353>::fn);                                    // 0x584: zero about half of the time
    vt.set(354, (void*)&Slot354);                                                // 0x588: (1), AL-only result like the real callee
    lab::CallMocks cm;
    cm.mock(0x004808E0, (void*)&M4808E0);
    cm.sites({0x004645E4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x640];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* self = blk + c.rng.below(64);                                   // vary the low byte of `this` (it ends up in the vf375 argument)
        g_self = self;
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 0x54B, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZActor_vf007(self, nullptr); });
    }
}
