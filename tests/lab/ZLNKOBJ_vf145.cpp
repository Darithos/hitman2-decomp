// Differential test: ZLNKOBJ_vf145 (0x0047F6F0) against the original code. The string at 0x00684AF0 (".anm") and the word 0x0068785C are declared globals with random
// contents per case (extension 0..6 chars; the word keeps a NUL in one of its bytes when the strip leaves the buffer's NUL in reach of the scan, see below). obj's slot 144
// is a NAKED mock: it logs obj, the string bytes behind its first argument (a stack buffer: compared by value) and the second argument, and returns either a scripted value or
// the EAX it was entered with (the vtable pointer the original loads), so a missing EAX preload is caught. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf145.cpp"

namespace {
uint32_t __cdecl H144(void* obj, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(144, obj, a[1]);
    const char* s = reinterpret_cast<const char*>(static_cast<uintptr_t>(a[0]));
    uint32_t n = 0;
    while (n < 300 && s[n] != 0) { lab::g_env.log.push_back(static_cast<uint8_t>(s[n])); ++n; }
    lab::g_env.log.push_back(n);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M144() {                                // __thiscall, two stack arguments, RET 8
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H144
        add  esp, 12
        ret  8
    }
}
char RandCh(lab::Rng& r) {
    char ch;
    do { ch = static_cast<char>(r.u32()); } while (ch == 0 || ch == '\\');
    return ch;
}
} // namespace

LAB_TEST(0x0047F6F0, 212, ZLNKOBJ_vf145) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, const char*, void*);
    const Fn original = (Fn)0x0047F6F0;
    lab::MockVT vt;
    vt.set(144, (void*)&M144);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    alignas(16) char path[0x100];
    alignas(16) char name[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(path, sizeof path);
    sc.add(name, sizeof name);
    sc.global(0x00684AF0, 8);
    sc.global(0x0068785C, 2);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        // extension string at 0x684AF0: 0..6 non-NUL chars + NUL (the rest of the 8 bytes random)
        const uint32_t extLen = c.rng.below(7);
        for (uint32_t k = 0; k < extLen; ++k) sc.setG<uint8_t>(0x00684AF0 + k, static_cast<uint8_t>(RandCh(c.rng)));
        sc.setG<uint8_t>(0x00684AF0 + extLen, 0);
        // path: a prefix with 1..3 backslashes, then the file part (>= extLen chars so the strip index is not negative)
        lab::fill(c.rng, path, sizeof path);
        uint32_t p = 0;
        const uint32_t segs = 1 + c.rng.below(3);
        for (uint32_t s = 0; s < segs; ++s) {
            const uint32_t sl = c.rng.below(6);
            for (uint32_t k = 0; k < sl; ++k) path[p++] = RandCh(c.rng);
            path[p++] = '\\';
        }
        const uint32_t fileLen = extLen + c.rng.below(40);
        for (uint32_t k = 0; k < fileLen; ++k) path[p++] = RandCh(c.rng);
        path[p] = 0;
        // the word: when the strip leaves fewer than 2 bytes before the old NUL, a fully non-NUL word would let the next scan read uninitialised stack: keep a NUL then
        const uint32_t mode = c.rng.below(4);
        if (extLen < 2 || mode == 0) sc.setG<uint16_t>(0x0068785C, (c.rng.coin() ? 0x005Fu : static_cast<uint16_t>(c.rng.u32() & 0xFF00u)));
        else if (mode == 1) sc.setG<uint16_t>(0x0068785C, 0x005Fu);
        // name
        lab::fill(c.rng, name, sizeof name);
        const uint32_t nl = c.rng.below(60);
        for (uint32_t k = 0; k < nl; ++k) name[k] = RandCh(c.rng);
        name[nl] = 0;
        void* const o = (c.rng.below(6) == 0) ? nullptr : (void*)obj;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, path, name, o); },
                  [&] { return h2::impl::ZLNKOBJ_vf145(self, nullptr, path, name, o); });
    }
}
