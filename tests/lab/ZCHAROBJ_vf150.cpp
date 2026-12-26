// Differential test: ZCHAROBJ_vf150 (0x004BB2E0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h); the engine object holds at +0xAE0 a text
// object with a mock vtable. Both virtual calls (text slot 0 with two stack args, this slot 149 with one) are NAKED mocks that sometimes return their ENTRY EAX unchanged or change
// only AL, as real callees may, so the reimplementation must preload EAX like the original (EAX = a1 at the first call, the pushed value at the second).
// The string argument is NULL, an empty string or a non-empty string.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZCHAROBJ_vf150.cpp"

namespace {
uint32_t scripted(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0:
    case 1: return eaxIn;                                                  // returns without writing EAX
    case 2: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // writes only AL
    default: return lab::ret32();                                          // full EAX
    }
}
uint32_t __cdecl HSlot0(void* ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) { lab::rec(0, ecxv, a0, a1); return scripted(eaxIn); }
uint32_t __cdecl HSlot149(void* ecxv, uint32_t eaxIn, uint32_t a0) { lab::rec(149, ecxv, a0); return scripted(eaxIn); }
__declspec(naked) void MSlot0() {                                          // __thiscall(ecx, a0, a1), RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call HSlot0
        add  esp, 16
        ret  8
    }
}
__declspec(naked) void MSlot149() {                                        // __thiscall(ecx, a0), RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call HSlot149
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x004BB2E0, 59, ZCHAROBJ_vf150) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, const char*);
    const Fn original = (Fn)0x004BB2E0;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t text[0x40];
    alignas(16) uint8_t strA[0x20];                                        // non-empty
    alignas(16) uint8_t strB[0x20];                                        // empty (first byte 0)
    lab::SysIf sys;
    lab::MockVT vtSelf, vtText;
    vtSelf.set(149, (void*)&MSlot149);
    vtText.set(0, (void*)&MSlot0);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(text, sizeof text);
    sc.add(strA, sizeof strA);
    sc.add(strB, sizeof strB);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, text, sizeof text);
        lab::fill(c.rng, strA, sizeof strA);
        lab::fill(c.rng, strB, sizeof strB);
        strA[0] = static_cast<uint8_t>(1 + c.rng.below(255));
        strB[0] = 0;
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(text, 0, vtText.slot);
        lab::putp(sys.engine, 0xAE0, text);
        const uint32_t pick = c.rng.below(4);
        const char* a2 = pick == 0 ? nullptr : pick == 1 ? reinterpret_cast<const char*>(strB) : reinterpret_cast<const char*>(strA);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZCHAROBJ_vf150(self, nullptr, a1, a2); });
    }
}
