// Differential test: ZLNKOBJ_vf198 (0x0047D1C0): EH-framed, 0x40DC-byte stack frame (__chkstk runs for real), a link-chain walk, a stream object on the stack and a list scan.
// Everything the function calls is mocked and logged:
//   this: block with a mock vtable (slots 170 -> the table Q (always), 166, 202 (AL scripted, upper bits junk or the ENTRY EAX: naked mock M202), 72, 199, 201); this+8 -> obj8 (+0x3C bit 0x800000 random), this+0x18 -> the list
//   object L (slots 18 / 21: the iterator state - the number of elements still to deliver - lives in the 0xC-byte stack buffer, which the vf18 mock fills completely), this+0x1C -> the 4-entry
//   table `arr` (0x18-byte entries: flags at +4, object pointer at +0x14), this+0x5C -> obj5C (slot 12), this+0x70 a byte, this+0xF7 a word.
//   The stream calls (sites 0x0047D2DC ctor, 0x0047D2F9, 0x0047D30B, 0x0047D3B0 dtor) are mocks that record the address of the stream object on first sight and log every later ECX
//   as "same / different" (stack addresses differ between the two runs), scribble over the stream buffer (the ctor and vf72 mock write the WHOLE 0x40C4-byte room) and log a hash of its
//   head, so the order and the identity of the buffer are compared. The iterator buffer (0xC bytes) is hashed by the vf21 mock.
// Q is a 4-record table (0x30-byte records: link int at +0x0C, kind byte at +0x2F); links are -1/negative or point strictly below the record (acyclic), so the walk terminates.
// The returned EAX is compared in full (typed uint32_t); results of the mocks have random upper bits (MockU32 / MockBool), so every EAX path of the header is distinguished.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLNKOBJ_vf198.cpp"

namespace {
constexpr unsigned kStr = 0x40C4;
// Slot 202: __thiscall, 4 stack arguments, RET 16. Like a real bool method it writes AL always and the rest of EAX only sometimes: on a third of the calls bits 8..31 stay as
// ENTERED (the original enters with EAX = o2[0x70], its first argument), so the full-EAX compare fails when the reimplementation does not preload EAX.
uint32_t __cdecl H202(void* ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(202, ecxv, a0, a1, a2, a3);
    const uint32_t r = lab::ret32();
    const uint32_t al = lab::retBool();
    return (((r >> 8) % 3u == 0 ? eaxIn : r) & 0xFFFFFF00u) | al;
}
__declspec(naked) void M202() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call H202
        add  esp, 24
        ret  16
    }
}
alignas(16) uint8_t g_self[0x100], g_obj8[0x80], g_obj5c[0x40], g_arr[0x80], g_Q[0xC0], g_O[4][0x80], g_L[0x40], g_L2[0x40], g_E[4][0x60];
lab::MockVT g_vtSelf, g_vt5c, g_vtL;
uint32_t g_str = 0;
int g_nE = 0;
bool g_tracedRun = false;                                       // the call in progress is the original under the single-step trace
struct Untrace {                                                // big memset/fill inside a mock: a trap per `rep stos` iteration would take minutes
    bool on;
    Untrace() : on(g_tracedRun) { if (on) lab::TraceOff(); }
    ~Untrace() { if (on) lab::TraceOn(); }
};

uint32_t hashBytes(const uint8_t* p, unsigned n) { Untrace u; uint32_t h = 2166136261u; for (unsigned i = 0; i < n; ++i) h = (h ^ p[i]) * 16777619u; return h; }
void scribble(void* strp) {                                       // a few scripted dwords at scripted offsets
    uint8_t* p = (uint8_t*)strp;
    for (int k = 0; k < 4; ++k) { const unsigned off = (lab::ret32() % (kStr - 8)) & ~3u; lab::put32(p, off, lab::ret32()); }
    lab::put32(p, 0, lab::ret32());
}
void fillRoom(void* strp) {                                       // the whole room: memset + random dwords
    Untrace u;
    uint8_t* p = (uint8_t*)strp;
    memset(p, (int)(lab::ret32() & 0xFF), kStr);
    scribble(p);
    lab::put32(p, kStr - 4, lab::ret32());
}
uint32_t __fastcall StrCtor(void* self, void*) {
    g_str = (uint32_t)(uintptr_t)self;
    lab::rec(0x005B1260u, nullptr);
    fillRoom(self);
    return lab::ret32();
}
uint32_t __fastcall StrFmt(void* self, void*, uint32_t a, uint32_t b) {            // 0x005B0B20 / 0x005B0A10 (same shape)
    lab::rec(0x005B0B20u, nullptr, (uint32_t)(uintptr_t)self - g_str, a, b);
    scribble(self);
    return lab::ret32();
}
uint32_t __fastcall StrFmt2(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005B0A10u, nullptr, (uint32_t)(uintptr_t)self - g_str, a, b);
    scribble(self);
    return lab::ret32();
}
uint32_t __fastcall StrDtor(void* self, void*) {
    lab::rec(0x005B12D0u, nullptr, (uint32_t)(uintptr_t)self - g_str, hashBytes((const uint8_t*)self, 0x400));
    return lab::ret32();
}
uint32_t __fastcall Vf72(void* self, void*, uint32_t a, uint32_t w, uint32_t strp) {
    lab::rec(72u, self, a, w, strp - g_str, hashBytes((const uint8_t*)(uintptr_t)strp, 0x400));
    fillRoom((void*)(uintptr_t)strp);
    return lab::ret32();
}
uint32_t __fastcall Vf170(void* self, void*) {
    lab::rec(170u, self);
    for (int k = 0; k < 4; ++k) lab::put32(g_O[k], 0x14, lab::ret32());      // memory the original read EARLIER (saved = obj[0x14]) changes under it: a re-read would differ
    return (uint32_t)(uintptr_t)g_Q;
}
uint32_t __fastcall Vf12(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(12u, self, a, b);
    for (int k = 0; k < 4; ++k) lab::put32(g_O[k], 0x70, lab::ret32());      // [ebp+0x70] is RE-READ before vf202 in the original
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
void toggleL() {                                                             // the list pointer this+0x18 is re-read before every vf21 call
    if (lab::ret32() & 1) lab::putp(g_self, 0x18, lab::get32(g_self, 0x18) == (uint32_t)(uintptr_t)g_L ? (void*)g_L2 : (void*)g_L);
}
void __fastcall Vf18(void* self, void*, uint8_t* buf) {
    lab::rec(18u, self);
    toggleL();
    for (unsigned i = 0; i < 0xC; ++i) buf[i] = (uint8_t)lab::ret32();
    lab::put32(buf, 0, (uint32_t)g_nE);
}
uint32_t __fastcall Vf21(void* self, void*, uint8_t* buf) {
    lab::rec(21u, self, hashBytes(buf, 0xC));
    toggleL();
    const uint32_t rem = lab::get32(buf, 0);
    if (rem == 0) return 0u;
    lab::put32(buf, 0, rem - 1);
    return (uint32_t)(uintptr_t)g_E[(rem - 1) & 3];
}
} // namespace

LAB_TEST(0x0047D1C0, 528, ZLNKOBJ_vf198) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047D1C0;
    lab::CallMocks cm;
    cm.mock(0x005B1260, (void*)&StrCtor);
    cm.mock(0x005B0B20, (void*)&StrFmt);
    cm.mock(0x005B0A10, (void*)&StrFmt2);
    cm.mock(0x005B12D0, (void*)&StrDtor);
    cm.sites({0x0047D2DC, 0x0047D2F9, 0x0047D30B, 0x0047D3B0});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtSelf.set(170, (void*)&Vf170);
    g_vtSelf.set(166, (void*)&lab::MockU32<166, uint32_t>::fn);
    g_vtSelf.set(202, (void*)&M202);
    g_vtSelf.set(72, (void*)&Vf72);
    g_vtSelf.set(199, (void*)&lab::MockU32<199, uint32_t, uint32_t>::fn);
    g_vtSelf.set(201, (void*)&lab::MockU32<201, uint32_t, uint32_t>::fn);
    g_vt5c.set(12, (void*)&Vf12);
    g_vtL.set(18, (void*)&Vf18);
    g_vtL.set(21, (void*)&Vf21);
    lab::Scene sc;
    c.traced = 3000 - 600;                                      // trace 600 original runs (the hashes / fills in the mocks make a traced run slow; coverage needs far fewer)
    sc.add(g_self, sizeof g_self); sc.add(g_obj8, sizeof g_obj8); sc.add(g_obj5c, sizeof g_obj5c); sc.add(g_arr, sizeof g_arr); sc.add(g_Q, sizeof g_Q);
    sc.add(g_O, sizeof g_O); sc.add(g_L, sizeof g_L); sc.add(g_L2, sizeof g_L2); sc.add(g_E, sizeof g_E);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self); lab::fill(c.rng, g_obj8, sizeof g_obj8); lab::fill(c.rng, g_obj5c, sizeof g_obj5c);
        lab::fill(c.rng, g_arr, sizeof g_arr); lab::fill(c.rng, g_Q, sizeof g_Q); lab::fill(c.rng, g_O, sizeof g_O);
        lab::fill(c.rng, g_L, sizeof g_L); lab::fill(c.rng, g_L2, sizeof g_L2); lab::fill(c.rng, g_E, sizeof g_E);
        lab::putp(g_self, 0, g_vtSelf.slot);
        lab::putp(g_self, 0x08, g_obj8);
        const bool nullL = c.rng.below(5) == 0;
        lab::putp(g_self, 0x18, nullL ? nullptr : g_L);
        lab::putp(g_self, 0x1C, g_arr);
        lab::putp(g_self, 0x5C, g_obj5c);
        if (c.rng.coin()) g_self[0x70] = 0;
        lab::put32(g_obj8, 0x3C, c.rng.coin() ? (lab::get32(g_obj8, 0x3C) | 0x800000u) : (lab::get32(g_obj8, 0x3C) & ~0x800000u));
        lab::putp(g_obj5c, 0, g_vt5c.slot);
        lab::putp(g_L, 0, g_vtL.slot);
        lab::putp(g_L2, 0, g_vtL.slot);
        for (int k = 0; k < 4; ++k) {
            uint8_t* e = g_arr + 0x18 * k;
            lab::putp(e, 0x14, g_O[c.rng.below(4)]);
            uint32_t fl = lab::get32(e, 4);
            fl = (c.rng.below(4) == 0) ? (fl & ~1u) : (fl | 1u);
            lab::put32(e, 4, fl);
            uint8_t* o = g_O[k];
            const uint32_t sel = c.rng.below(6);
            lab::put32(o, 0x44, sel < 3 ? 1u : sel == 3 ? 2u : sel == 4 ? 0u : c.rng.u32());
            // Q record k
            uint8_t* q = g_Q + 0x30 * k;
            const uint32_t ls = c.rng.below(4);
            const uint32_t link = (k == 0 || ls == 0) ? ((c.rng.below(3) == 0) ? 0x80000000u : 0xFFFFFFFFu) : c.rng.below((uint32_t)k);
            lab::put32(q, 0x0C, link);
            q[0x2F] = (c.rng.below(5) == 0) ? 3 : (uint8_t)c.rng.u32();
            // list elements: the +0x48 field (e+4+0x44) is the marker
            lab::put32(g_E[k], 0x48, c.rng.coin() ? 0xFFFFFFFEu : c.rng.u32());
        }
        g_nE = (int)c.rng.below(5);
        const uint32_t idx = c.rng.below(4);
        const uint32_t flag = (c.rng.below(4) == 0) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32() | ((c.rng.below(4) == 0) ? 0u : 1u);
        const bool willTrace = c.traced < 3000;                  // exactly the condition lab::Orig tests: this run of the original is single-stepped
        lab::Both(c, sc, c.rng.u32(), [&] { g_str = 0; g_tracedRun = willTrace; return original(g_self, idx, flag); }, [&] { g_str = 0; g_tracedRun = false; return h2::impl::ZLNKOBJ_vf198(g_self, nullptr, idx, flag); });
    }
}
