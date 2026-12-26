// Differential test: ZTreeGroup_vf202 (0x00456D00) against the original code (box query + visibility cull of the hit list; x87).
//  * this->slot201 (0x324) returns the query object (vtable slot 7 = the 3-pointer query) or null a quarter of the time (EAX = 0);
//  * the query record A (0x54 bytes on the stack of the original) is initialised by the mocked ctor 0x005C83A0 (the whole record is filled with scripted dwords), then partly
//    overwritten by the function; the slot-7 mock logs the whole record, C and D (x87 results, floats include NaN / infinity), and writes the hit count A+0x50 (0..5, often 0);
//  * all other callees get stack addresses, so the mocks log CONTENTS (A, B, C, D, E, F, G, H as dwords) and never the stack pointers; each one fills its output region completely;
//  * the flag argument a7 (read as a byte) is zero a third of the time; 0x005C4D00 returns AL = random bool: items are culled by a swap-remove with the last list entry, the list array
//    and the returned final count are compared;
//  * the hit list holds up to 5 item pointers (the items themselves are only passed as `this` / item+0x40).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf202.cpp"

namespace {
void LogDw(const void* p, int n) { for (int i = 0; i < n; ++i) lab::g_env.log.push_back(lab::get32(p, 4 * i)); }
void FillDw(void* p, int n) { for (int i = 0; i < n; ++i) lab::put32(p, 4 * i, lab::ret32()); }
uint32_t fspecial(uint32_t r, uint32_t v) {
    switch (r & 15) {
        case 0: return 0x7FC00000u | (v & 0xFFFFu);
        case 1: return 0x7F800001u + (v & 0xFFFu);
        case 2: return 0xFF800000u;
        case 3: return 0x7F800000u;
        case 4: return 0u;
        default: return v;
    }
}
uint32_t __fastcall M5C83A0(void* a, void*) { lab::rec(0x005C83A0, nullptr); FillDw(a, 21); return lab::ret32(); }
uint32_t __fastcall M5C5FC0(void* ecxv, void* b) { lab::rec(0x005C5FC0, ecxv); LogDw(b, 3); return lab::ret32(); }
uint32_t __fastcall M5C2080(void* e, void* a3) { lab::rec(0x005C2080, a3); FillDw(e, 9); return lab::ret32(); }
uint32_t __fastcall M5BCC50(void* item, void*, void* g) { lab::rec(0x005BCC50, item); FillDw(g, 3); return lab::ret32(); }
uint32_t __fastcall M5C2BE0(void* f, void*) { lab::rec(0x005C2BE0, nullptr); FillDw(f, 9); return lab::ret32(); }
uint32_t __fastcall M5BCED0(void* item, void*, void* f, void* g) { lab::rec(0x005BCED0, item); LogDw(f, 9); LogDw(g, 3); return lab::ret32(); }
uint32_t __cdecl H5C4D00(void* e, void* h, uint32_t a5, void* f, void* g, uint32_t it40) {
    lab::rec(0x005C4D00, nullptr, a5, it40);
    LogDw(e, 9);
    LogDw(h, 3);
    LogDw(f, 9);
    LogDw(g, 3);
    const uint32_t r = lab::ret32();
    return (lab::ret32() & 0xFFFFFF00u) | ((r & 1) ? 1u : 0u);
}
__declspec(naked) void M5C4D00() {              // ecx = E, edx = &H, four stack arguments (RET 16)
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push edx
        push ecx
        call H5C4D00
        add  esp, 24
        ret  16
    }
}
uint32_t __fastcall MS7(void* self, void*, uint32_t a, uint32_t cc, uint32_t d) {
    lab::rec(7u, self);
    LogDw((void*)(uintptr_t)a, 21);
    LogDw((void*)(uintptr_t)cc, 3);
    LogDw((void*)(uintptr_t)d, 3);
    const uint32_t r = lab::ret32();
    lab::put32((void*)(uintptr_t)a, 0x50, (r % 4 == 0) ? 0u : 1 + (r >> 4) % 5);
    return lab::ret32();
}
uint32_t __fastcall MS39(void* self, void*, uint32_t e, uint32_t h) {
    lab::rec(39u, self);
    LogDw((void*)(uintptr_t)e, 9);
    LogDw((void*)(uintptr_t)h, 3);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00456D00, 548, ZTreeGroup_vf202) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, void*, const void*, const void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00456D00;
    lab::CallMocks cm;
    cm.mock(0x005C83A0, (void*)&M5C83A0);
    cm.mock(0x005C5FC0, (void*)&M5C5FC0);
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.mock(0x005BCC50, (void*)&M5BCC50);
    cm.mock(0x005C2BE0, (void*)&M5C2BE0);
    cm.mock(0x005BCED0, (void*)&M5BCED0);
    cm.mock(0x005C4D00, (void*)&M5C4D00);
    cm.sites({0x00456D33, 0x00456D9B, 0x00456E6F, 0x00456EAB, 0x00456EB7, 0x00456ECB, 0x00456EF4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT selfVt, qVt;
    selfVt.set(39, (void*)&MS39);
    qVt.set(7, (void*)&MS7);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t q[0x40];
    alignas(16) uint8_t list[0x20];
    alignas(16) uint8_t a3[0x40];
    alignas(16) uint8_t centre[0x10];
    alignas(16) uint8_t extent[0x10];
    alignas(16) uint8_t items[6][0x50];
    lab::g_retPtrs = {nullptr, q, q, q};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(q, sizeof q);
    sc.add(list, sizeof list);
    sc.add(a3, sizeof a3);
    sc.add(centre, sizeof centre);
    sc.add(extent, sizeof extent);
    for (auto& it : items) sc.add(it, sizeof it);
    selfVt.set(201, (void*)&lab::MockPtr<201, uint32_t>::fn);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, q, sizeof q);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, a3, sizeof a3);
        for (auto& it : items) lab::fill(c.rng, it, sizeof it);
        for (int k = 0; k < 3; ++k) {
            lab::put32(centre, 4 * k, fspecial(c.rng.u32(), lab::specialF32(c.rng)));
            lab::put32(extent, 4 * k, fspecial(c.rng.u32(), lab::specialF32(c.rng)));
        }
        lab::putp(self, 0, selfVt.slot);
        lab::putp(q, 0, qVt.slot);
        for (int k = 0; k < 6; ++k) lab::putp(list, 4 * k, items[k]);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a6 = c.rng.u32();
        const uint32_t a7 = c.rng.below(3) == 0 ? (c.rng.u32() & 0xFFFFFF00u) : (c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, list, a1, a2, a3, centre, extent, a6, a7); },
                  [&] { return h2::impl::ZTreeGroup_vf202(self, nullptr, list, a1, a2, a3, centre, extent, a6, a7); });
    }
}
