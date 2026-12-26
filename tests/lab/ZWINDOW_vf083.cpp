// Differential test: ZWINDOW_vf083 (0x004C4030) against the original code. Lab v2: the one direct call 0x0043E670 (__thiscall, no stack args) is mocked; every virtual call is a vtable mock:
//   this vtable:  170 (+0x2A8) -> the manager object or null    127 (+0x1FC, 1 arg)    9 (+0x24) -> the parent object    177 (+0x2C4) -> zero about half of the time
//   manager vtable: 155 (+0x26C, 3 args; scribbles the flags dword the function re-reads afterwards)    180 (+0x2D0, 1 arg)
// Memory the original reads: dword[this+8] -> flags object (dword at +0x3C, bit 0x800), parent+0xC -> class block whose UNALIGNED dword at +0x23 is compared with 0x0010002E.
// EAX is compared in full. The original calls the manager's vf180 with EAX = the manager pointer (the vf170 result stays in EAX through `mov edx,[eax]` / `mov ecx,eax`), and a real vf180
// can return without writing EAX completely. The manager's slot-180 mock is therefore a naked pass-through that sees the entry EAX and, per call, either returns it unchanged (no write),
// writes only AL, or writes a full scripted EAX; so the compare also checks that the reimplementation enters vf180 with EAX = the manager (preload thunk).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINDOW_vf083.cpp"

namespace {
uint8_t* g_mgr = nullptr;       // what this.vf170 returns in the current case (null or the manager)
uint8_t* g_parent = nullptr;    // what this.vf9 returns
uint8_t* g_flagsObj = nullptr;  // dword[this+8]; the manager's vf155 mock scribbles its flags dword
void* __fastcall vf083_Slot170(void* self, void*) { lab::rec(170, self); return g_mgr; }
void* __fastcall vf083_Slot9(void* self, void*) { lab::rec(9, self); return g_parent; }
uint32_t __fastcall vf083_Slot155(void* self, void*, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(155, self, a, b, c3);
    lab::put32(g_flagsObj, 0x3C, lab::ret32());                  // a store the original must re-read afterwards (R3)
    return lab::ret32();
}
uint32_t __cdecl H180(void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(180, self, a[0]);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                          // returns without writing EAX
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | ((r >> 8) & 0xFFu);     // writes AL only
    return lab::ret32();                                                     // full write
}
__declspec(naked) void M180() {              // __thiscall, one stack argument (RET 4): calls H180(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H180
        add  esp, 12
        ret  4
    }
}
}

LAB_TEST(0x004C4030, 131, ZWINDOW_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);                    // plain RET; EAX as described in the header of the reimplementation
    const Fn original = (Fn)0x004C4030;
    lab::MockVT vt, vtm;
    vt.set(170, (void*)&vf083_Slot170);
    vt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    vt.set(9, (void*)&vf083_Slot9);
    vt.set(177, (void*)&lab::MockZ<177>::fn);
    vtm.set(155, (void*)&vf083_Slot155);
    vtm.set(180, (void*)&M180);
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&lab::MockU32<0x0043E670>::fn);
    cm.sites({0x004C4034});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], mgr[0x40], parent[0x40], cls[0x60], flagsObj[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sc.add(parent, sizeof parent);
    sc.add(cls, sizeof cls);
    sc.add(flagsObj, sizeof flagsObj);
    g_parent = parent;
    g_flagsObj = flagsObj;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, parent, sizeof parent);
        lab::fill(c.rng, cls, sizeof cls);
        lab::fill(c.rng, flagsObj, sizeof flagsObj);
        lab::putp(self, 0, vt.slot);
        lab::putp(mgr, 0, vtm.slot);
        lab::putp(self, 8, flagsObj);
        lab::putp(parent, 0xC, cls);
        const uint32_t r = c.rng.u32();
        g_mgr = (r & 7) == 0 ? nullptr : mgr;                    // null manager: the early vf127 path
        // the class block's dword at the odd offset +0x23: equal to 0x0010002E about half of the time, sometimes one bit off
        switch ((r >> 3) & 3) {
            case 0: case 1: lab::put32(cls, 0x23, 0x0010002Eu); break;
            case 2: lab::put32(cls, 0x23, 0x0010002Eu ^ (1u << ((r >> 5) & 31))); break;
            default: break;                                      // random
        }
        // the flags dword: bit 0x800 set / clear, other bits random (the original tests bit 3 of the second byte only)
        const uint32_t fl = lab::get32(flagsObj, 0x3C);
        lab::put32(flagsObj, 0x3C, ((r >> 8) & 1) ? (fl | 0x800u) : (fl & ~0x800u));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::ZWINDOW_vf083(self, nullptr); });
    }
}
