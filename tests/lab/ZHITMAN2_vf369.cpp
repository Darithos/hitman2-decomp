// Differential test: ZHITMAN2_vf369 (0x0051EAF0) against the original code (RET 4; EAX = a dword of `this` or 0; `*out` = 1 on some paths). Mocks:
//   this vtable: slots 309 / 308 / 311 (thiscall, no args: an entity object or NULL; 309 and 308 also REWRITE this+0x440 a quarter of the time: the original reads the flags a second time after them),
//   slot 310 (full random EAX, zero half the time), slot 239 (+0x3BC, ONE arg 0xB, NAKED: leaves the EAX it was entered with half the time, else AL = 0 / non-zero)
//   entity vtable (receivers esi / edi / esi2): slot 115 (ONE arg 0x1007D2, full EAX, AL = 0 / non-zero), slots 177 and 203 (NAKED pass-through: return their ENTRY EAX when that is a pointer the
//   original can safely dereference, else a "name object"), vtable slot 0 = &Q.vtable (so that an object pointer that leaked as the vtable pointer still dispatches safely);
//   Q (name object) vtable: slot 185 (NAKED, EDX logged: 2 / entry EAX / random), slot 196 (NAKED: codes 0..12 / entry EAX); Q+4 = a name string or NULL (= "<NONAME>").
//   0x00619070 strcmpi (cdecl, 7 call sites): 0 or non-zero (a pointer into the 0x2000-byte aligned scratch block `scr`, or +-1); 0x005B2020 (ECX = name, EDX = "*Poison*"): 0 or non-zero.
// The flags (this+0x440) are bit 0x1000 / bit 0x800 / neither / the POINTER of `scr` (0x2000-aligned: bits 11 and 12 clear), so that the leaky-callee case "EAX at the call = flags" is a valid
// pointer; [scr+4] holds a name pointer. The EAX preloads (flags, ((EAX & ~0xFF) | this[0x1154]), vtable pointers, object pointers) are all observable: the naked mocks return their entry EAX.
// `out` is a separate block or, sometimes, a field of `this` that the function returns (the store of 1 happens before the load of the result). The names include "Pizza" exactly (the 6-byte
// repe cmpsb), prefixes and case variants. All of EAX compared; post-state covers this, scr, entities, Q objects, names and out.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf369.cpp"

namespace {
uint8_t* g_scr = nullptr;                       // VirtualAlloc'ed: 64 KB aligned, so address bits 11 and 12 are clear
uint8_t* g_self = nullptr;
lab::MockVT* g_vtEnt = nullptr;
std::vector<void*> g_ents, g_qs;

uint32_t U(const void* p) { return (uint32_t)(uintptr_t)p; }
bool safeEax(uint32_t e) {
    return e - U(g_scr) < 0x2000u || e - U(g_vtEnt->slot) < sizeof(g_vtEnt->slot);
}
void* pickEnt() {
    const uint32_t r = lab::ret32();
    if (r % 5 == 0) return nullptr;
    return g_ents[(r >> 4) % g_ents.size()];
}
void* pickQ() { return g_qs[lab::ret32() % g_qs.size()]; }
uint32_t newFlags(lab::Rng& r) {
    switch (r.below(5)) {
        case 0: return r.u32() | 0x1000u;
        case 1: return (r.u32() | 0x800u) & ~0x1000u;
        case 2: return r.u32() & ~0x1800u;
        case 3: return U(g_scr);
        default: return r.u32();
    }
}
void MaybeFlags() {
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0) lab::put32(g_self, 0x440, newFlags(lab::g_env.ret));
}
uint32_t __fastcall M309(void* self, void*) { lab::rec(309, self); MaybeFlags(); return U(pickEnt()); }
uint32_t __fastcall M308(void* self, void*) { lab::rec(308, self); MaybeFlags(); return U(pickEnt()); }
uint32_t __fastcall M311(void* self, void*) { lab::rec(311, self); return U(pickEnt()); }
uint32_t __fastcall M310(void* self, void*) { lab::rec(310, self); const uint32_t r = lab::ret32(); return (r & 1) ? (r | 2) : 0u; }
uint32_t __fastcall M115(void* self, void*, uint32_t a) {
    lab::rec(115, self, a);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 1u) ? (((r >> 1) | 1u) & 0xFFu) : 0u);
}
uint32_t __cdecl H177(uint32_t ecxv, uint32_t eaxIn) {
    lab::rec(177, (void*)(uintptr_t)ecxv);
    const uint32_t r = lab::ret32();
    if (safeEax(eaxIn) && r % 3 == 0) return eaxIn;
    return U(pickQ());
}
__declspec(naked) void M177() { __asm { push eax
                                        push ecx
                                        call H177
                                        add  esp, 8
                                        ret } }
uint32_t __cdecl H203(uint32_t ecxv, uint32_t eaxIn) {
    lab::rec(203, (void*)(uintptr_t)ecxv);
    const uint32_t r = lab::ret32();
    if (safeEax(eaxIn) && r % 3 == 0) return eaxIn;
    return U(pickQ());
}
__declspec(naked) void M203() { __asm { push eax
                                        push ecx
                                        call H203
                                        add  esp, 8
                                        ret } }
uint32_t __cdecl H185(uint32_t ecxv, uint32_t edxv, uint32_t eaxIn) {
    lab::rec(185, (void*)(uintptr_t)ecxv, edxv);
    const uint32_t r = lab::ret32();
    switch (r % 4u) { case 0: case 3: return 2u; case 1: return eaxIn; default: return lab::ret32(); }
}
__declspec(naked) void M185() { __asm { push eax
                                        push edx
                                        push ecx
                                        call H185
                                        add  esp, 12
                                        ret } }
uint32_t __cdecl H196(uint32_t ecxv, uint32_t edxv, uint32_t eaxIn) {
    lab::rec(196, (void*)(uintptr_t)ecxv, edxv);
    const uint32_t r = lab::ret32();
    if (r % 5u == 0) return eaxIn;
    return (r >> 3) % 13u;
}
__declspec(naked) void M196() { __asm { push eax
                                        push edx
                                        push ecx
                                        call H196
                                        add  esp, 12
                                        ret } }
uint32_t __cdecl H239(uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(239, (void*)(uintptr_t)ecxv, a1);
    const uint32_t r = lab::ret32();
    if (r % 3u == 0) return eaxIn;                                             // returns without writing EAX
    return (r & 0xFFFFFF00u) | (((r >> 8) & 1u) ? 0u : (((r >> 9) | 1u) & 0xFFu));
}
__declspec(naked) void M239() {             // ONE stack arg, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H239
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl M619070(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0) return 0u;
    switch ((r >> 2) % 4u) { case 0: return 1u; case 1: return 0xFFFFFFFFu; default: return U(g_scr) + ((r >> 8) % 0x2000u); }
}
uint32_t __fastcall M5B2020(const char* nameStr, const char* pat) {
    lab::rec(0x005B2020, nullptr, (uint32_t)(uintptr_t)nameStr, (uint32_t)(uintptr_t)pat);
    const uint32_t r = lab::ret32();
    switch (r % 3u) { case 0: return 0u; case 1: return 0xFFFFFFFFu; default: return lab::ret32() | 0x100u; }
}
}

LAB_TEST(0x0051EAF0, 735, ZHITMAN2_vf369) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*);
    const Fn original = (Fn)0x0051EAF0;
    g_scr = static_cast<uint8_t*>(VirtualAlloc(nullptr, 0x2000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!g_scr) { c.fail("VirtualAlloc failed"); return; }
    lab::MockVT vtSelf, vtEnt, vtQ;
    g_vtEnt = &vtEnt;
    vtSelf.set(309, (void*)&M309); vtSelf.set(308, (void*)&M308); vtSelf.set(311, (void*)&M311); vtSelf.set(310, (void*)&M310); vtSelf.set(239, (void*)&M239);
    vtEnt.set(115, (void*)&M115); vtEnt.set(177, (void*)&M177); vtEnt.set(203, (void*)&M203);
    vtEnt.slot[0] = vtQ.slot;
    vtQ.set(185, (void*)&M185); vtQ.set(196, (void*)&M196);
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&M619070);
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.sites({0x0051EB92, 0x0051EBD2, 0x0051EBF2, 0x0051EC04, 0x0051EC16, 0x0051EC28, 0x0051EC82, 0x0051EDA0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1180], ents[4][0x40], qs[4][0x40], names[10][32], outb[0x10];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_scr, 0x2000);
    for (auto& e : ents) { sc.add(e, sizeof e); g_ents.push_back(e); }
    for (auto& q : qs) { sc.add(q, sizeof q); g_qs.push_back(q); }
    for (auto& n : names) sc.add(n, sizeof n);
    sc.add(outb, sizeof outb);
    static const char* const kNames[] = {"CrateGrocery", "Pizza", "BowlSushi", "DrinkingGlassChampagne", "DrinkingGlassWater", "Sausages", "CloseCombatChloroform", "Suitcase",
                                         "Pi", "Pizz", "pizza", "PizzaX", "", "Xyz", "Pizza"};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_scr, 0x2000);
        for (auto& e : ents) { lab::fill(c.rng, e, sizeof e); lab::putp(e, 0, vtEnt.slot); }
        for (auto& q : qs) { lab::fill(c.rng, q, sizeof q); lab::putp(q, 0, vtQ.slot); }
        for (auto& n : names) {
            std::memset(n, 0, sizeof n);
            const char* t = kNames[c.rng.below(sizeof kNames / sizeof kNames[0])];
            std::memcpy(n, t, std::strlen(t));
            if (c.rng.below(8) == 0) for (size_t k = std::strlen(t) + 1; k < sizeof n; ++k) n[k] = (char)c.rng.u32();    // junk after the NUL
        }
        for (auto& q : qs) lab::putp(q, 4, c.rng.below(6) == 0 ? nullptr : (void*)names[c.rng.below(10)]);
        lab::putp(g_scr, 4, names[c.rng.below(10)]);
        lab::putp(self, 0, vtSelf.slot);
        lab::put32(self, 0x440, newFlags(c.rng));
        if (c.rng.below(3) == 0) self[0x1154] = 0;
        if (c.rng.below(3) == 0) self[0x1128] = 0;
        uint32_t* outp = reinterpret_cast<uint32_t*>(outb);
        if (c.rng.below(5) == 0) {
            static const uint32_t offs[] = {0xE30, 0xE48, 0xF88};
            outp = reinterpret_cast<uint32_t*>(self + offs[c.rng.below(3)]);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, outp); }, [&] { return h2::impl::ZHITMAN2_vf369(self, nullptr, outp); });
    }
    VirtualFree(g_scr, 0, MEM_RELEASE);
    g_scr = nullptr;
    g_ents.clear();
    g_qs.clear();
}
