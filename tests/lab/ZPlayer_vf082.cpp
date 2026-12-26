// Differential test: ZPlayer_vf082 (0x0045C410) against the original code. Lab v2:
//  * the direct calls are mocked: 0x00480700 (__thiscall, no stack args; it sometimes REWRITES the pointer at this+0x6C, which the original reads after the call) and 0x00404C80, which in
//    the real exe is a single `ret` (it leaves EAX alone): a naked pass-through mock that logs ECX and returns EAX unchanged;
//  * the virtual slots 256, 380, 62 are plain mocks; slot 33 fills the original's two stack buffers (a: 3 dwords, b: all 9 dwords of the 36-byte matrix); slot 211 (the LAST virtual call, whose
//    result is the function's EAX) is a naked mock that logs both buffers by value and then either returns a scripted EAX or writes NO EAX at all -- the original returns the EAX it had at
//    the call (`mov eax,[esi]` = the vtable pointer), which the reimplementation must reproduce. It also sometimes rewrites the dword at this+8, which the original reads
//    AFTER the slot-211 call (the `this` of 0x00404C80, a bare `ret`).
// The full EAX, the call log and the post-state (this, the byte written through this+0x6C) are compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZPlayer_vf082.cpp"

namespace {
uint8_t* g_self = nullptr;                                                   // the block both sides work on
uint8_t* g_blk[2] = {};                                                      // the two blocks this+0x6C can point at
uint32_t g_eaxIn = 0;                                                        // EAX at the entry of the slot-211 mock

// Every mock logs a snapshot of what the original has stored so far (the byte behind this+0x6C, the three floats at +0x585/+0x589/+0x58D, the byte at +0x43B): the ORDER of the
// stores relative to the calls is part of the behaviour.
void Snap() {
    const uint32_t p = lab::get32(g_self, 0x6C);
    lab::g_env.log.push_back(*reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p)));
    lab::g_env.log.push_back(lab::get32(g_self, 0x585));
    lab::g_env.log.push_back(lab::get32(g_self, 0x589));
    lab::g_env.log.push_back(lab::get32(g_self, 0x58D));
    lab::g_env.log.push_back(g_self[0x43B]);
}
void __fastcall Slot256(void* self, void*, uint32_t a) { lab::rec(256, self, a); Snap(); }
void __fastcall Slot380(void* self, void*) { lab::rec(380, self); Snap(); }
void __fastcall Slot62(void* self, void*, uint32_t a, uint32_t b) { lab::rec(62, self, a, b); Snap(); }

void __fastcall Slot33(void* self, void*, uint32_t* b, uint32_t* a) {        // fills BOTH stack buffers completely
    lab::rec(33, self);
    Snap();
    for (int k = 0; k < 3; ++k) a[k] = lab::ret32();
    for (int k = 0; k < 9; ++k) b[k] = lab::ret32();
}
uint32_t __cdecl H211(void* self, const uint32_t* b, const uint32_t* a) {
    lab::rec(211, self);
    Snap();
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(b[k]);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(a[k]);
    const uint32_t k = lab::ret32();
    if (k & 2) lab::put32(g_self, 8, lab::ret32());                          // the original reads this+8 (the argument of 0x00404C80) AFTER this call: it must see the new value
    if (k & 1) return g_eaxIn;                                               // writes nothing to EAX: the EAX of the call comes back
    return lab::ret32();
}
__declspec(naked) void Slot211() {                                           // __thiscall, 2 stack args (b, a), RET 8
    __asm {
        mov  g_eaxIn, eax
        push dword ptr [esp + 8]                                             // a
        push dword ptr [esp + 8]                                             // b
        push ecx
        call H211
        add  esp, 12
        ret  8
    }
}
uint32_t __fastcall M480700(void* self, void*) {
    lab::rec(0x00480700, self);
    Snap();
    const uint32_t k = lab::ret32();
    if (k & 1) lab::putp(g_self, 0x6C, g_blk[(k >> 1) & 1]);                 // the pointer is read after this call
    return lab::ret32();
}
uint32_t __cdecl H404C80(void* ecxv) { lab::rec(0x00404C80, ecxv); Snap(); return 0; }
__declspec(naked) void M404C80() {                                           // the real 0x00404C80 is a bare `ret`: __thiscall, no stack args, EAX untouched
    __asm {
        push eax
        push ecx
        call H404C80
        add  esp, 4
        pop  eax
        ret
    }
}
} // namespace

LAB_TEST(0x0045C410, 143, ZPlayer_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0045C410;
    lab::MockVT vt;
    vt.set(256, (void*)&Slot256);
    vt.set(380, (void*)&Slot380);
    vt.set(62, (void*)&Slot62);
    vt.set(33, (void*)&Slot33);
    vt.set(211, (void*)&Slot211);
    lab::CallMocks cm;
    cm.mock(0x00480700, (void*)&M480700);
    cm.mock(0x00404C80, (void*)&M404C80);
    cm.sites({0x0045C42C, 0x0045C495});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x600];
    alignas(16) uint8_t blk[2][0x10];
    g_self = self;
    g_blk[0] = blk[0];
    g_blk[1] = blk[1];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk[0], sizeof blk[0]);
    sc.add(blk[1], sizeof blk[1]);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk[0], sizeof blk[0]);
        lab::fill(c.rng, blk[1], sizeof blk[1]);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x6C, blk[c.rng.u32() & 1]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf082(self, nullptr); });
    }
}
