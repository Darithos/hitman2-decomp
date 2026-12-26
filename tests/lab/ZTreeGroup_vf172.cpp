// Differential test: ZTreeGroup_vf172 (0x00455990) against the original code. Lab v2: the member object at this+0x77 (two candidates + null) and the argument object have
// vtable mocks; the direct calls 0x00455B00 and 0x00455CF0 are call mocks. The member mocks sometimes REPOINT this+0x77 (the original re-reads it before each use, so the test
// fails if the reimplementation caches it), the vf188 result (junk in the upper bytes) and the 0x00455CF0 result reach EAX and are compared in full.
// vf188 is a naked EAX pass-through: the original calls it with EAX = the argument object's vtable pointer (`mov eax,[edi]`) and real vf188 methods can return without writing EAX
// completely (0x004569F0 is `mov al,[ecx+0x76] ; ret`, 0x00593180 / 0x005FAA80 similar). Per call the mock returns the entry EAX unchanged, writes only AL, or writes a full scripted EAX;
// that EAX only reaches the function's result when its low byte is 0, so the argument object's vtable is copied to two places in memory, one whose address has a zero low byte
// (the leaked vtable pointer then shows in the result) and one whose low byte is not 0 (the leaked value then steers the branch to 0x00455CF0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf172.cpp"

namespace {
alignas(16) uint8_t g_self[0xA0];
alignas(16) uint8_t g_ma[0x40], g_mb[0x40], g_x[0x40];

void setMember(uint32_t sel) {                                    // 0 -> ma, 1 -> mb, 2 -> null
    lab::putp(g_self, 0x77, sel == 0 ? (void*)g_ma : sel == 1 ? (void*)g_mb : nullptr);
}
// member vf15(obj): sometimes switches the member to the other candidate (never to null: the original calls through it right after)
uint32_t __fastcall Slot15(void* self, void*, void* obj) {
    lab::rec(15, self, obj);
    const uint32_t r = lab::ret32();
    if (r & 1) setMember((r >> 1) & 1);
    return lab::ret32();
}
// member vf5(): zero about half of the time (then the member is dropped); sometimes switches the member to ma / mb / null before the original re-reads it
uint32_t __fastcall Slot5(void* self, void*) {
    lab::rec(5, self);
    const uint32_t r = lab::ret32();
    if (r & 1) setMember((r >> 1) % 3);
    const uint32_t z = lab::ret32();
    return (z & 1) ? (z | 2) : 0u;
}
// the scalar deleting destructor: vf0(1)
uint32_t __fastcall Slot0(void* self, void*, uint32_t flag) {
    lab::rec(0, self, flag, lab::get32(g_self, 0x77));
    return lab::ret32();
}
// vf187 / vf188 of the argument object and the two direct callees log this+0x77 as well: the original clears it right after the destructor call, before these
uint32_t __fastcall Slot187(void* self, void*) {
    lab::rec(187, self, lab::get32(g_self, 0x77));
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
uint32_t __cdecl H188(void* self, uint32_t eaxIn) {
    lab::rec(188, self, lab::get32(g_self, 0x77));
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) return eaxIn;                                          // returns without writing EAX
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | lab::retBool();         // writes AL only
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();                    // full write, AL = 0/1
}
__declspec(naked) void Slot188() {          // __thiscall, no stack arguments (plain RET): calls H188(ecx, eax) and returns its result in EAX
    __asm {
        push eax
        push ecx
        call H188
        add  esp, 8
        ret
    }
}
alignas(256) uint8_t g_vtmem[0x1100];       // two copies of the argument object's vtable: at +0x000 (low address byte 0) and at +0x844 (low byte 0x44)
uint32_t __fastcall Reg55B00(void* self, void*, void* obj) {
    lab::rec(0x00455B00, self, obj, lab::get32(g_self, 0x77));
    return lab::ret32();
}
uint32_t __fastcall Reg55CF0(void* self, void*, void* obj) {
    lab::rec(0x00455CF0, self, obj, lab::get32(g_self, 0x77));
    return lab::ret32();
}
}

LAB_TEST(0x00455990, 98, ZTreeGroup_vf172) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00455990;
    lab::MockVT vt;
    vt.set(15, (void*)&Slot15);
    vt.set(5, (void*)&Slot5);
    vt.set(0, (void*)&Slot0);
    vt.set(187, (void*)&Slot187);                                 // AL = 0/1, junk above
    vt.set(188, (void*)&Slot188);
    memcpy(g_vtmem, vt.slot, sizeof vt.slot);
    memcpy(g_vtmem + 0x844, vt.slot, sizeof vt.slot);
    lab::CallMocks cm;
    cm.mock(0x00455B00, (void*)&Reg55B00);
    cm.mock(0x00455CF0, (void*)&Reg55CF0);                        // its EAX is the function's EAX when it runs
    cm.sites({0x004559D2, 0x004559E8});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_ma, sizeof g_ma);
    sc.add(g_mb, sizeof g_mb);
    sc.add(g_x, sizeof g_x);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_ma, sizeof g_ma);
        lab::fill(c.rng, g_mb, sizeof g_mb);
        lab::fill(c.rng, g_x, sizeof g_x);
        lab::putp(g_self, 0, vt.slot);
        lab::putp(g_ma, 0, vt.slot);
        lab::putp(g_mb, 0, vt.slot);
        lab::putp(g_x, 0, c.rng.coin() ? (const void*)g_vtmem : (const void*)(g_vtmem + 0x844));
        setMember(c.rng.below(2));                               // the original dereferences the member at once: it must be non-null on entry
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_x); },
                  [&] { return h2::impl::ZTreeGroup_vf172(g_self, nullptr, g_x); });
    }
}
