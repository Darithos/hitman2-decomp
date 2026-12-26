// Differential test: ZGEOM_vf006 (0x0043BC30) against the original code.
//   * 0x0042BDE0 (ZLoadGame operator>>, __thiscall, one stack arg = a pointer it writes a dword through) is mocked by hand: it logs the dword at the pointer BEFORE writing
//     (for the second call the pointer is the original's own ARGUMENT SLOT, which holds the `load` pointer until the callee overwrites it), and it sometimes does NOT write
//     (a short read), so the result must follow the slot's initial value exactly. The stack address itself is not logged (original and reimplementation differ there).
//   * vf17 (slot 17) is mocked and sometimes re-points this->0x10 to another block, so the "this->0x10 is read AFTER vf17" order is checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;                                            // the mock `this` (to tell the pointer into it from the stack slot)
uint8_t* g_subA = nullptr;
uint8_t* g_subB = nullptr;

uint32_t __fastcall LoadMock(void* self, void*, uint32_t* p) {
    const bool inSelf = reinterpret_cast<uint8_t*>(p) == g_self + 0x14;
    lab::rec(0x0042BDE0, self, inSelf ? 1u : 2u, *p);                 // which pointer, and what it holds before the write
    const uint32_t k = lab::ret32();
    if (inSelf) {
        *p = lab::ret32();
    } else {
        switch (k & 7) {
            case 0: break;                                            // short read: the slot keeps the `load` pointer
            case 1: case 2: case 3: *p = 0; break;
            default: *p = lab::ret32() | 0x100u; break;               // non-zero
        }
    }
    return lab::ret32();
}
uint32_t __fastcall Slot17(void* self, void*) {
    lab::rec(17, self);
    const uint32_t k = lab::ret32();
    if (k & 1) lab::putp(g_self, 0x10, (k & 2) ? g_subA : g_subB);   // re-point this->0x10
    return lab::ret32();
}
}

LAB_TEST(0x0043BC30, 63, ZGEOM_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                 // RET 4; EAX = 1 or (this->0x10 & 0xFFFFFF00) | 1
    const Fn original = (Fn)0x0043BC30;
    lab::MockVT vt;
    vt.set(17, (void*)&Slot17);
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&LoadMock);
    cm.sites({0x0043BC3E, 0x0043BC4A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], subA[0x40], subB[0x40], load[0x20];
    g_self = self; g_subA = subA; g_subB = subB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(subA, sizeof subA);
    sc.add(subB, sizeof subB);
    sc.add(load, sizeof load);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, subA, sizeof subA);
        lab::fill(c.rng, subB, sizeof subB);
        lab::fill(c.rng, load, sizeof load);
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x10, (c.rng.u32() & 1) ? subA : subB);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, load); },
                  [&] { return h2::impl::ZGEOM_vf006(self, nullptr, load); });
    }
}
