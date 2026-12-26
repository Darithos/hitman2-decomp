// Differential test: CSelectList_Save (0x0055AA90, __thiscall, one stack argument, RET 4) against the original code.
// this = a 0x140-byte block: this[0x106] (the element count) in -1..5, the handles at +0x86 random; this+0x9E holds the embedded list object's vtable (slot 5, no argument: returns n in -1..4 or a big negative value).
// this's own slot 54 (one argument) and the stream's slot 4 (two arguments) are NAKED pass-throughs that log their entry EAX and often return it unchanged / with only AL replaced (their EAX
// reaches the result: callee-EAX rule). Direct calls: 0x0042BDC0 / 0x0042BE00 (thiscall, one argument; MockU32: their result is the n <= 0 path's EAX), 0x00424310 (thiscall, one argument).
// g_pSysInterface (lab::SysIf) is read once per element. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CSelectList_Save.cpp"

namespace {
uint32_t sv_Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl sv_H54(uint32_t eaxIn, void* self, uint32_t a) { lab::rec(54, self, a, eaxIn); return sv_Leak(eaxIn); }
uint32_t __cdecl sv_H4(uint32_t eaxIn, void* self, uint32_t a, uint32_t b) { lab::rec(4, self, a, b, eaxIn); return sv_Leak(eaxIn); }
__declspec(naked) void sv_M54() {               // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call sv_H54
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void sv_M4() {                // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call sv_H4
        add  esp, 16
        ret  8
    }
}
uint32_t __fastcall sv_slot5(void* self, void*) { lab::rec(5, self); const uint32_t r = lab::ret32(); return (r & 7) ? (uint32_t)((int)(r % 6) - 1) : (r | 0x80000000u); }   // -1..4, or a big negative count
} // namespace

LAB_TEST(0x0055AA90, 392, CSelectList_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0055AA90;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x0055AAA9, 0x0055AAB8, 0x0055AAC6, 0x0055AAD1, 0x0055AADF, 0x0055AAED, 0x0055AAFB, 0x0055AB09, 0x0055AB17, 0x0055AB25, 0x0055AB35, 0x0055AB45, 0x0055AB55,
              0x0055AB65, 0x0055AB75, 0x0055AB85, 0x0055ABB0, 0x0055ABB8, 0x0055ABDF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtList, vtStream;
    vtSelf.set(54, (void*)&sv_M54);
    vtList.set(5, (void*)&sv_slot5);
    vtStream.set(4, (void*)&sv_M4);
    alignas(16) uint8_t self[0x140], stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(self, 0x9E, vtList.slot);
        lab::putp(stream, 0, vtStream.slot);
        lab::put32(self, 0x106, (uint32_t)((int)c.rng.below(7) - 1));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CSelectList_Save(self, nullptr, stream); });
    }
}
