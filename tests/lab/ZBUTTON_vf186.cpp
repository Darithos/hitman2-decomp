// Differential test: ZBUTTON_vf186 (0x004BED60) against the original code.
//   vf207 (slot 207): mock returning a random EAX whose low byte is zero half of the time (the original tests AL only).
//   vf205 (slot 205, one stack arg): naked mock that logs ecx, the ENTRY EAX and the argument, and returns either (entry EAX & 0xFFFFFF00 | random byte) or a full random value:
//       the original's EAX at the call is the vf207 result (flag 0) or the vtable pointer (flag 1); only a thunk that preloads it makes the log and the result agree.
//   0x004BFB60 (the two tail-jump sites 0x004BED8D / 0x004BED9F): naked mock that logs ecx and the ENTRY EAX and returns the entry EAX unchanged half of the time (like the real callee's
//       `[this+0x70] == 0x20` path), else a full random value.
// The original is called through lab::EaxThunk with a random entry EAX (entryEax of ours); the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/ui/ZBUTTON_vf186.cpp"

namespace {
uint32_t __fastcall M207(void* self, void*) {
    lab::rec(207, self);
    const uint32_t r = lab::ret32();
    return (r & 2) ? (r & 0xFFFFFF00u) : (r | 1u);
}
uint32_t __cdecl H205(void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(205, ecxv, a1, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
    return lab::ret32();
}
__declspec(naked) void M205() {             // __thiscall, one stack arg, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H205
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl HFB60(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x004BFB60, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void MFB60() {            // __thiscall, no stack args, RET
    __asm {
        push eax
        push ecx
        call HFB60
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004BED60, 70, ZBUTTON_vf186) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004BED60);
    const Fn original = th.as<Fn>();
    lab::MockVT vt;
    vt.set(207, (void*)&M207);
    vt.set(205, (void*)&M205);
    lab::CallMocks cm;
    cm.mock(0x004BFB60, (void*)&MFB60);
    cm.sites({0x004BED8D, 0x004BED9F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        switch (c.rng.below(5)) {                                              // state at +0xA4: 1 about 40% of the time
            case 0: case 1: lab::put32(self, 0xA4, 1); break;
            case 2: lab::put32(self, 0xA4, 0); break;
            case 3: lab::put32(self, 0xA4, 2); break;
            default: if (lab::get32(self, 0xA4) == 1) lab::put32(self, 0xA4, 3); break;
        }
        switch (c.rng.below(5)) {                                              // flags at +0x70: 0x20 about a fifth of the time
            case 0: lab::put32(self, 0x70, 0x20); break;
            case 1: lab::put32(self, 0x70, 0x21); break;
            default: if (lab::get32(self, 0x70) == 0x20) lab::put32(self, 0x70, 0x30); break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBUTTON_vf186(self, k); });
    }
}
