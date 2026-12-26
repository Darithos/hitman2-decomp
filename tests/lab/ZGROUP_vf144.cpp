// Differential test: ZGROUP_vf144 (0x004410E0) against the original code (RET 8, thiscall; EAX = this / a payload / a recursive result / 0). Every callee is mocked (callmock.h):
//   this vtable slot 9 (+0x24, naked pass-through: result 0, its ENTRY EAX = the vtable pointer, or random)
//   0x00619070 strcmpi, 0x005A0E90 strrchr, 0x005A0ED0 strchr (cdecl, 2 args), 0x00619100 strnicmp (cdecl, 3 args), 0x00429240 (thiscall, node -> 0/1; 0 for a NULL node or a NULL payload like
//   the real one), 0x005B2020 (the wildcard compare: __fastcall-style, ECX = node name, EDX = the search string, plain RET): scripted results; strrchr/strchr return a pointer INTO the search
//   string (or NULL) so the pointer arithmetic (component length, p + 1) is meaningful;
//   payload vtable slot 144 (+0x240, naked pass-through, TWO stack args (p + 1, 0), logs ECX/EDX/args; returns 0, its ENTRY EAX or random).
// Fixture: this+0x50 = the head of a chain of 1..6 links (+0x30 flags, +0x54 payload (sometimes NULL), +0x60 next); payloads (+0 vtable, +4 name or NULL, +0xC class object with the flags dword at the
// unaligned +0x23, +0x30 flags); search strings built from {R, O, T, backslash, a, b}, with a 'ROOT\' prefix a third of the time (the 5-byte repe cmpsb match / every mismatch position, lengths 0..14
// around the `len > 5` boundary); startLink is a link of the chain (path A) or 0 (path B). The 5 bytes at 0x00685170 (a .data string literal) are a declared global (real 'ROOT\' 7/8 of the time, random otherwise); the strings at 0x00684578 / 0x00684A94 are only passed / used by address.
// The original uses the argument slots as variables (not observable). EAX compared in full; post-state covers every block.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf144.cpp"

namespace {
uint32_t slen(const char* s) { uint32_t n = 0; while (s[n]) ++n; return n; }
uint32_t pickRet(uint32_t zeroOneIn) { return zeroOneIn; }

uint32_t __cdecl H9(void* ecxv, uint32_t eaxIn) {
    lab::rec(9, ecxv);
    const uint32_t r = lab::ret32();
    switch (r % 3u) { case 0: return 0; case 1: return eaxIn; default: return lab::ret32() | 1u; }
}
__declspec(naked) void M9() { __asm { push eax
                                      push ecx
                                      call H9
                                      add  esp, 8
                                      ret } }
uint32_t __cdecl M619070(const char* a, const char* b) {
    lab::rec(0x00619070, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b);
    const uint32_t r = lab::ret32();
    return (r & 3u) == 0 ? 0u : (r | 4u);
}
uint32_t __cdecl MStrChr(uint32_t addr, const char* s, uint32_t ch) {
    lab::rec(addr, nullptr, (uint32_t)(uintptr_t)s, ch);
    const uint32_t r = lab::ret32();
    if (r & 1u) return 0;
    const uint32_t n = slen(s);
    if (n >= 8 && (r & 6u) == 0) return (uint32_t)(uintptr_t)(s + 8);          // a first component of 8 characters = strlen("<NONAME>") (a NULL-named child matches the length)
    return (uint32_t)(uintptr_t)(s + (r >> 8) % (n + 1));
}
uint32_t __cdecl M5A0E90(const char* s, uint32_t ch) { return MStrChr(0x005A0E90, s, ch); }
uint32_t __cdecl M5A0ED0(const char* s, uint32_t ch) { return MStrChr(0x005A0ED0, s, ch); }
uint32_t __cdecl M619100(const char* a, const char* b, uint32_t n) {
    lab::rec(0x00619100, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b, n);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? 0u : ((r & 2u) ? 1u : 0xFFFFFFFFu);
}
uint32_t __fastcall M429240(void* node, void*) {
    lab::rec(0x00429240, node);
    const uint32_t r = lab::ret32();
    if (node == nullptr) return 0;
    if (lab::get32(node, 0x54) == 0) return 0;
    return (r & 3u) ? 1u : 0u;
}
uint32_t __fastcall M5B2020(const char* nodeName, const char* name) {
    lab::rec(0x005B2020, nullptr, (uint32_t)(uintptr_t)nodeName, (uint32_t)(uintptr_t)name);
    const uint32_t r = lab::ret32();
    switch (r % 4u) { case 0: return 0; case 1: return 1; case 2: return 0xFFFFFFFFu; default: return lab::ret32() | 0x100u; }
}
uint32_t __cdecl H240(void* ecxv, uint32_t edxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(144, ecxv, edxv, a1, a2);
    const uint32_t r = lab::ret32();
    switch (r % 3u) { case 0: return 0; case 1: return eaxIn; default: return lab::ret32() | 1u; }
}
__declspec(naked) void M240() {            // __thiscall virtual, TWO stack args, RET 8
    __asm {
        push dword ptr [esp + 8]        // a2
        push dword ptr [esp + 8]        // a1
        push eax
        push edx
        push ecx
        call H240
        add  esp, 20
        ret  8
    }
}
void makeName(lab::Rng& r, char* buf, size_t cap) {
    static const char alpha[] = {'R', 'O', 'T', '\\', 'a', 'b', 'a', '\\'};
    size_t n = 0;
    const bool prefix = r.below(3) == 0;
    if (prefix) { const char* p = "ROOT\\"; for (int k = 0; k < 5; ++k) buf[n++] = p[k]; }
    uint32_t extra = r.below(10);
    for (uint32_t k = 0; k < extra && n < cap - 1; ++k) buf[n++] = alpha[r.below(sizeof alpha)];
    if (prefix && r.below(4) == 0 && n >= 5) buf[r.below(5)] ^= 0x20;           // a mismatch at one of the five positions
    if (r.below(10) == 0) n = r.below((uint32_t)n + 1);                          // sometimes a short one
    buf[n] = 0;
    for (size_t k = n + 1; k < cap; ++k) buf[k] = (char)r.u32();
}
}

LAB_TEST(0x004410E0, 508, ZGROUP_vf144) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, void*);
    const Fn original = (Fn)0x004410E0;
    lab::MockVT vtSelf, vtPay;
    vtSelf.set(9, (void*)&M9);
    vtPay.set(144, (void*)&M240);
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&M619070);
    cm.mock(0x005A0E90, (void*)&M5A0E90);
    cm.mock(0x005A0ED0, (void*)&M5A0ED0);
    cm.mock(0x00619100, (void*)&M619100);
    cm.mock(0x00429240, (void*)&M429240);
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.sites({0x004410F9, 0x0044111D, 0x00441189, 0x004411D3, 0x004411F4, 0x00441238, 0x00441262, 0x004412B9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], links[6][0x70], pays[6][0x40], cls[4][0x30], names[8][16], search[48];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& l : links) sc.add(l, sizeof l);
    for (auto& p : pays) sc.add(p, sizeof p);
    for (auto& k : cls) sc.add(k, sizeof k);
    for (auto& n : names) sc.add(n, sizeof n);
    sc.add(search, sizeof search);
    sc.global(0x00685170, 5);                       // "ROOT\\" string literal in .data (read by the repe cmpsb): declared, normally its real bytes, sometimes random
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& l : links) lab::fill(c.rng, l, sizeof l);
        for (auto& p : pays) lab::fill(c.rng, p, sizeof p);
        for (auto& k : cls) lab::fill(c.rng, k, sizeof k);
        for (auto& n : names) {
            const uint32_t len = c.rng.below(10);
            for (uint32_t k = 0; k < 16; ++k) n[k] = (char)('a' + c.rng.below(3));
            n[len] = 0;
        }
        makeName(c.rng, reinterpret_cast<char*>(search), sizeof search);
        sc.randomizeGlobals(c.rng);
        if (c.rng.below(8) != 0) { static const char kRoot[5] = {'R', 'O', 'O', 'T', '\\'}; for (int k = 0; k < 5; ++k) sc.setG<uint8_t>(0x00685170 + k, (uint8_t)kRoot[k]); }
        lab::putp(self, 0, vtSelf.slot);
        // chain of 1..6 links in a shuffled order
        int order[6] = {0, 1, 2, 3, 4, 5};
        for (int k = 5; k > 0; --k) { const int j = (int)c.rng.below(k + 1); const int t = order[k]; order[k] = order[j]; order[j] = t; }
        const int nl = 1 + (int)c.rng.below(6);
        for (int k = 0; k < nl; ++k) lab::putp(links[order[k]], 0x60, k + 1 < nl ? (void*)links[order[k + 1]] : nullptr);
        lab::putp(self, 0x50, links[order[0]]);
        for (int k = 0; k < 6; ++k) {
            // payloads
            lab::putp(links[k], 0x54, c.rng.below(6) == 0 ? nullptr : (void*)pays[k]);
            if (c.rng.below(3) == 0) lab::put32(links[k], 0x30, 0);
            lab::putp(pays[k], 0, vtPay.slot);
            lab::putp(pays[k], 4, c.rng.below(5) == 0 ? nullptr : (void*)names[c.rng.below(8)]);
            lab::putp(pays[k], 0xC, cls[c.rng.below(4)]);
            if (c.rng.below(3) == 0) lab::put32(pays[k], 0x30, 0);
            else if (c.rng.below(3) == 0) lab::put32(pays[k], 0x30, 0x802u & c.rng.u32());
        }
        for (int k = 0; k < 4; ++k) {
            uint32_t f = lab::get32(cls[k], 0x23);
            f = c.rng.coin() ? (f | 0x100000u) : (f & ~0x100000u);
            lab::put32(cls[k], 0x23, f);
        }
        void* const start = c.rng.coin() ? nullptr : (void*)links[order[c.rng.below(nl)]];
        const char* const nameArg = reinterpret_cast<const char*>(search);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nameArg, start); }, [&] { return h2::impl::ZGROUP_vf144(self, nullptr, nameArg, start); });
    }
}
