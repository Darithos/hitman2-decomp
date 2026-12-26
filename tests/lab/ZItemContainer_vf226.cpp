// Differential test: ZItemContainer_vf226 (0x00479950) against the original code. The direct call 0x00479820 and the virtual slots 19 (on the container), 9 (on the
// +0x6E object), 115 and 176 (on the object slot 9 returns) are mocked.
// Branches driven: flag bit 10 clear (-> slot 19), set with slot-115 AL == 0 (-> slot 19), set with AL != 0 (-> slot 176 with ([this+0x6E], [this+0x7C])).
// Slot 115 returns junk above AL (only AL may be tested). The 0x00479820 and slot-9 mocks rewrite [this+0x6E] / [this+0x7C], which the original re-reads
// after those calls, and slot 9 returns one of two different objects.
//
// Slot 176 (`o2.vf176([this+0x6E], [this+0x7C])`, RET 8) is a naked EAX pass-through mock. Like the real methods (a bare `ret 8`; ZItemTemplate's 0x00473250 ...) it sometimes returns WITHOUT
// writing EAX, sometimes writes only AL, sometimes a full EAX; the caller's EAX comes back in the first two cases, and in the original it is `o2` (the object slot 9 returned: a test
// block, compared by value). The full EAX is compared, so it is only right when the reimplementation preloads EAX = o2 (naked thunk ZItemContainer_vf226_CallThisEax2).
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemContainer_vf226.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_pA = nullptr;
uint8_t* g_pB = nullptr;
void mutate() {
    if (lab::ret32() & 1) lab::put32(g_self, 0x7C, lab::ret32());
    if (lab::ret32() & 1) lab::putp(g_self, 0x6E, (lab::ret32() & 1) ? g_pA : g_pB);
}
uint32_t __fastcall M479820(void* self, void*, uint32_t a) {                // this = container
    lab::rec(0x00479820, self, a);
    mutate();
    return lab::ret32();
}
uint32_t __cdecl H176(void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(176, self, a, b);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                  // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);         // only AL written
        default: return lab::ret32();                                          // full EAX written
    }
}
__declspec(naked) void M176() {             // __thiscall with 2 stack arguments (RET 8): calls H176(ecx, eax, a, b) and returns its result in EAX
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H176
        add  esp, 16
        ret  8
    }
}
void* __fastcall M9(void* self, void*) {                                    // this = the +0x6E object
    lab::rec(9, self);
    mutate();
    return lab::retPtr();
}
}

LAB_TEST(0x00479950, 113, ZItemContainer_vf226) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00479950;
    lab::MockVT vtSelf, vtP, vtO;
    vtSelf.set(19, (void*)&lab::MockU32<19>::fn);                                         // no stack args
    vtP.set(9, (void*)&M9);
    vtO.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);                               // AL = 0/1, junk above
    vtO.set(176, (void*)&M176);
    alignas(16) uint8_t self[0x100], pA[0x40], pB[0x40], qA[0x80], qB[0x80], oA[0x40], oB[0x40];
    g_self = self; g_pA = pA; g_pB = pB;
    lab::g_retPtrs = {oA, oB};
    lab::CallMocks cm;
    cm.mock(0x00479820, (void*)&M479820);
    cm.sites({0x00479978});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(pA, sizeof pA); sc.add(pB, sizeof pB); sc.add(qA, sizeof qA); sc.add(qB, sizeof qB); sc.add(oA, sizeof oA); sc.add(oB, sizeof oB);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, pA, sizeof pA); lab::fill(c.rng, pB, sizeof pB);
        lab::fill(c.rng, qA, sizeof qA); lab::fill(c.rng, qB, sizeof qB); lab::fill(c.rng, oA, sizeof oA); lab::fill(c.rng, oB, sizeof oB);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(pA, 0, vtP.slot); lab::putp(pB, 0, vtP.slot);
        lab::putp(oA, 0, vtO.slot); lab::putp(oB, 0, vtO.slot);
        lab::putp(pA, 8, qA); lab::putp(pB, 8, qB);
        lab::putp(self, 0x6E, c.rng.coin() ? pA : pB);
        for (uint8_t* q : {qA, qB}) {                                                     // the flag word: only bit 10 matters
            switch (c.rng.below(6)) {
                case 0: lab::put32(q, 0x3C, 0x400u); break;
                case 1: lab::put32(q, 0x3C, 0u); break;
                case 2: lab::put32(q, 0x3C, 0xFFFFFFFFu); break;
                case 3: lab::put32(q, 0x3C, 0xFFFFFBFFu); break;
                case 4: lab::put32(q, 0x3C, lab::get32(q, 0x3C) | 0x400u); break;               // random word, bit 10 set
                default: lab::put32(q, 0x3C, lab::get32(q, 0x3C) & ~0x400u); break;             // random word, bit 10 clear
            }
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZItemContainer_vf226(self, nullptr, a1, a2); });
    }
}
