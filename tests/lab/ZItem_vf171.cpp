// Differential test: ZItem_vf171 (0x004746C0) against the original code. EAX is compared in full. Direct calls mocked (callmock.h), virtual slots through MockVT tables, g_pSysInterface via sysif.h:
//  * this slots: 48 (arg 0; FULL random EAX), 11 / 12 (no args), 87 (args word, s: logs the word and the string object: a stack address is logged as a marker + a hash of its bytes);
//  * 0x00424330 (GeomRefToPtr, 1 arg; ECX = the engine object): returns 0 or the template object `o`, which sits at a random byte offset inside an arena so that its low byte (= AL when the slot-182
//    method returns without writing EAX) is zero or non-zero;
//  * o slot 182 (args a1, 0; RET 8): NAKED EAX pass-through mock: returns the entry EAX unchanged (ZItemTemplate_vf182-like paths do that), or writes only AL, or a full EAX; AL is zero about half of the
//    time. The test fails if the reimplementation does not preload EAX = o for this call (a version with a plain vcall returns different bits 8..31);
//  * 0x005B1260 (scratch string stream ctor, plain RET): fills the WHOLE 0x40C4-byte object (memset + 12 scripted dwords at hashed offsets, vtable of the string-object mock at +0), logs nothing about the address;
//  * 0x005B12D0 (its destructor, plain RET): logs a hash of 98 sampled dwords of the 0x40C4-byte object (the first 32, every 0x100th byte, the last dword; a full hash is too slow for the single-stepped original), so the object passed and the writes of slot 19 are proven, returns a FULL random EAX (bits 8..31 reach the result);
//  * string object slot 19 (args fmt, a1): logs (fmt, a1) with the object logged as marker / pointer, and writes a scripted dword at +0x10 of the object (proves the order against the destructor).
// The test blocks are static (not on the stack) so that the stack/non-stack logic of the mocks is meaningful. The string object is either the caller-supplied block (a2) or, when a2 == 0, the 0x40C4-byte local of the function. The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
// The destructor result is STACK JUNK in the real game (see the header of src/items/ZItem_vf171.cpp); the mock returns a scripted value, so the comparison is exact here.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/ZItem_vf171.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
// Offsets of the 0x40C4-byte object that are hashed (a full hash of 16 KB per call is too slow for the single-stepped original): the first 32 dwords, every 0x100th byte, the last dword.
unsigned sampleOff(unsigned k) { return k < 32 ? k * 4 : k < 32 + 65 ? (k - 32) * 0x100 : 0x40C0; }
const unsigned kSamples = 32 + 65 + 1;
uint32_t hashObj(const void* p) {
    uint32_t h = 2166136261u;
    for (unsigned k = 0; k < kSamples; ++k) h = (h ^ lab::get32(p, sampleOff(k))) * 16777619u;
    return h;
}
const void* tag(const void* p) { return onStack(p) ? reinterpret_cast<const void*>(0x57AC0000u) : p; }

void* g_o = nullptr;
void* g_vtZs = nullptr;

uint32_t __fastcall M48(void* self, void*, uint32_t a) {
    lab::rec(48, self, a);
    return lab::ret32();
}
uint32_t __fastcall M87(void* self, void*, uint32_t w, uint32_t s) {
    const void* const sp = reinterpret_cast<const void*>(static_cast<uintptr_t>(s));
    lab::rec(87, self, w, lab::u32Of(tag(sp)));
    if (onStack(sp)) lab::g_env.log.push_back(hashObj(sp));
    return lab::ret32();
}
uint32_t __fastcall M424330(void* ecx, void*, uint32_t ref) {
    lab::rec(0x00424330, ecx, ref);
    return (lab::ret32() & 3) == 0 ? 0u : lab::u32Of(g_o);
}
uint32_t __cdecl H182(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(182, self, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r % 4) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written (AL zero a third of the time)
        case 2: return (lab::ret32() & 0xFFFFFF00u);                           // full EAX, AL = 0
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M182() {             // __thiscall (a1, a2), RET 8: calls H182(ecx, eax, a1, a2) and returns its result in EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H182
        add  esp, 16
        ret  8
    }
}
uint32_t __fastcall MCtor(void* self, void*) {
    lab::rec(0x005B1260, nullptr);
    memset(self, static_cast<int>(lab::ret32() & 0xFF), 0x40C4);
    for (int k = 0; k < 12; ++k) { const unsigned off = sampleOff(lab::ret32() % kSamples); lab::put32(self, off, lab::ret32()); }
    lab::put32(self, 0x40C0, lab::ret32());
    lab::putp(self, 0, g_vtZs);
    return lab::ret32();
}
uint32_t __fastcall MDtor(void* self, void*) {
    lab::rec(0x005B12D0, nullptr);
    lab::g_env.log.push_back(hashObj(self));
    return lab::ret32();
}
uint32_t __fastcall M19(void* self, void*, uint32_t fmt, uint32_t a) {
    lab::rec(19, tag(self), fmt, a);
    lab::put32(self, 0x10, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004746C0, 266, ZItem_vf171) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004746C0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005B1260, (void*)&MCtor);
    cm.mock(0x005B12D0, (void*)&MDtor);
    cm.sites({0x00474739, 0x00474758, 0x004747A5});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) static uint8_t self[0x100], blk8[0x80], arena[0x400], zsb[0x80];
    lab::MockVT vtSelf, vtO, vtZs;
    vtSelf.set(48, (void*)&M48);
    vtSelf.set(11, (void*)&lab::MockU32<11>::fn);
    vtSelf.set(12, (void*)&lab::MockU32<12>::fn);
    vtSelf.set(87, (void*)&M87);
    vtO.set(182, (void*)&M182);
    vtZs.set(19, (void*)&M19);
    g_vtZs = vtZs.slot;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk8, sizeof blk8);
    sc.add(arena, sizeof arena);
    sc.add(zsb, sizeof zsb);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk8, sizeof blk8);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, zsb, sizeof zsb);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 8, blk8);
        g_o = arena + (c.rng.u32() % 0x200u);
        lab::putp(g_o, 0, vtO.slot);
        lab::putp(zsb, 0, vtZs.slot);
        uint32_t a1;
        switch (c.rng.below(5)) {
            case 0: a1 = lab::get32(self, 0x5C); break;                         // equal to the current value: the early return
            case 1: a1 = 1u; break;
            case 2: a1 = 0u; break;
            case 3: a1 = c.rng.below(4); break;
            default: a1 = c.rng.u32(); break;
        }
        void* const a2 = (c.rng.u32() & 3) == 0 ? nullptr : static_cast<void*>(zsb);   // null: the function formats into its own local object
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZItem_vf171(self, nullptr, a1, lab::u32Of(a2)); });
    }
}
