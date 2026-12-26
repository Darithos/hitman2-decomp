// Differential test: FUN_004010b0 (0x004010B0, true register input ECX = root string, no stack argument, plain RET; 97 bytes) against the
// original. Both are entered through __fastcall pointers with ECX = the root block and a random EDX (the original overwrites EDX first).
// Root: a NUL-terminated string of nonzero random bytes, length 0 / 1 / 3 / random up to 0x1F0 (lengths above 0xF3 run into the findData
// region at +0x100 of the same frame, as in the original). Globals 0x00680640..0x0068064B (declared, 12 bytes): the image's
// "streams.wav\0" or 11 random nonzero bytes with the NUL at a random position 0..11 (always one NUL inside: the real API reads the path up
// to its NUL, and a path without one would run into unwritten frame bytes; rule (bi)).
// IAT 0x0063B1AC (KERNEL32!FindFirstFileA, __stdcall, 2 arguments: the real API pops 8): patched in the lab's private image with a __stdcall
// mock that logs the distance findData - path (must be 0x100), the path length and its bytes (FNV-1a hash + the first and last dwords),
// writes scripted bytes into the 0x140-byte findData, and returns -1 / 0xFFFFFF00 / 0x000000FF / 0 / random (full EAX compared: AL = 0/1
// and bits 8..31 from the handle). The real API never runs (the lab maps the exe with unresolved imports) and the absolute stack address of
// the path is not compared (only the distance and the contents).
#include "lab.h"
#include "../../src/engine/FUN_004010b0.cpp"

namespace {
uint32_t __stdcall b0_MockFindFirst(const char* path, uint8_t* fd) {
    uint32_t len = 0, hash = 2166136261u;
    while (path[len] != '\0') { hash = (hash ^ (uint8_t)path[len]) * 16777619u; ++len; }
    uint32_t first = 0, last = 0;
    if (len >= 4) { memcpy(&first, path, 4); memcpy(&last, path + len - 4, 4); }
    lab::rec(0x0063B1ACu, nullptr, (uint32_t)(fd - (const uint8_t*)path), len, hash, first, last);
    memset(fd, (int)(lab::ret32() & 0xFF), 0x140);
    for (int k = 0; k < 4; ++k) ((uint32_t*)fd)[lab::ret32() % 0x50] = lab::ret32();
    switch (lab::ret32() % 5) {
        case 0: return 0xFFFFFFFFu;
        case 1: return 0xFFFFFF00u;
        case 2: return 0x000000FFu;
        case 3: return 0u;
        default: return lab::ret32();
    }
}
struct b0_IatPatch {
    uintptr_t slot; uint32_t old;
    b0_IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~b0_IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x004010B0, 97, FUN_004010b0) {
    typedef uint32_t(__fastcall * Fn)(const char*, uint32_t);
    const Fn original = (Fn)0x004010B0;
    b0_IatPatch patch(0x0063B1AC, (void*)&b0_MockFindFirst);
    alignas(16) uint8_t root[0x200];
    lab::Scene sc;
    sc.add(root, sizeof root);
    sc.global(0x00680640, 12);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, root, sizeof root);
        uint32_t len;
        switch (c.rng.below(5)) {
            case 0: len = 0; break;
            case 1: len = 1; break;
            case 2: len = 3; break;
            default: len = c.rng.below(0x1F1); break;
        }
        for (uint32_t k = 0; k < len; ++k) if (root[k] == 0) root[k] = (uint8_t)(1u + c.rng.below(255));
        root[len] = 0;
        sc.randomizeGlobals(c.rng);
        if (c.rng.below(3) == 0) {
            sc.setG<uint32_t>(0x00680640, 0x65727473u);   // "stre"
            sc.setG<uint32_t>(0x00680644, 0x2E736D61u);   // "ams."
            sc.setG<uint32_t>(0x00680648, 0x00766177u);   // "wav\0"
        } else {
            const uint32_t nul = c.rng.below(4) == 0 ? c.rng.below(12) : 11u;
            for (uint32_t k = 0; k < 12; ++k) {
                uint8_t v = sc.getG<uint8_t>(0x00680640 + k);
                if (k == nul) v = 0;
                else if (k < nul && v == 0) v = (uint8_t)(1u + c.rng.below(255));
                sc.setG<uint8_t>(0x00680640 + k, v);
            }
        }
        const uint32_t edxv = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original((const char*)root, edxv); },
                  [&] { return h2::impl::FUN_004010b0((const char*)root, (void*)(uintptr_t)edxv); });
    }
}
