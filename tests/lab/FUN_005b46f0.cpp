// Differential test: FUN_005b46f0 (0x005B46F0), zip central-directory writer. The stream object (this->0x15) gets a mock vtable: slot 3 Tell
// (RET 4; naked pass-through of its entry EAX), slot 4 Seek (RET 0xC), slot 5 Read (RET 0xC: fills ALL `size` bytes of the caller's buffer with scripted data), slot 6 Write (RET 0xC:
// logs size, handle and a hash of all size bytes; the pointer itself only when it is not on the stack, since the buffers are locals).
// Both entry tables get 0..4 entries; name lengths are mostly small, sometimes up to 0xFFF4 (the original's buffer room). EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b46f0.cpp"

namespace {
bool UicB46OnStack(const void* p) {
    uint8_t probe;
    const uintptr_t a = (uintptr_t)p, s = (uintptr_t)&probe;
    return a > s - 0x40000 && a < s + 0x100000;
}
// Tell: NAKED pass-through (callee-EAX rule): logs its entry EAX and returns it unchanged in about a third of the calls.
uint32_t __cdecl UicB46TellLog(void* self, uint32_t h, uint32_t eaxIn) {
    lab::rec(3, self, h, eaxIn);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? eaxIn : lab::ret32();
}
__declspec(naked) void UicB46Tell() {
    __asm {
        push eax
        push dword ptr [esp + 8]
        push ecx
        call UicB46TellLog
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall UicB46Seek(void* self, void*, uint32_t h, uint32_t off, uint32_t org) { lab::rec(4, self, h, off, org); return lab::ret32(); }
uint32_t __fastcall UicB46Read(void* self, void*, uint8_t* p, uint32_t n, uint32_t h) {
    lab::rec(5, self, n, h, UicB46OnStack(p) ? 0xC0DEu : (uint32_t)(uintptr_t)p);
    const uint32_t r = lab::ret32();
    memset(p, (int)(r & 0xFF), n);
    for (int k = 0; k < 4 && n >= 4; ++k) { const uint32_t at = lab::ret32() % (n - 3); const uint32_t v = lab::ret32(); memcpy(p + at, &v, 4); }
    return lab::ret32();
}
uint32_t __fastcall UicB46Write(void* self, void*, const uint8_t* p, uint32_t n, uint32_t h) {
    lab::rec(6, self, n, h, UicB46OnStack(p) ? 0xC0DEu : (uint32_t)(uintptr_t)p);
    uint32_t hash = n, w;                                  // dword-wise hash (cheap under single-stepping) + the tail bytes
    uint32_t i = 0;
    for (; i + 4 <= n; i += 4) { memcpy(&w, p + i, 4); hash = (hash ^ w) * 16777619u; }
    for (; i < n; ++i) hash = (hash ^ p[i]) * 31u;
    lab::g_env.log.push_back(hash);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005B46F0, 477, FUN_005b46f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = reinterpret_cast<Fn>(0x005B46F0);
    lab::MockVT vt;
    vt.set(3, (void*)&UicB46Tell);
    vt.set(4, (void*)&UicB46Seek);
    vt.set(5, (void*)&UicB46Read);
    vt.set(6, (void*)&UicB46Write);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x20];
    alignas(16) uint8_t tabA[4 * 0x2A + 8];
    alignas(16) uint8_t tabB[4 * 0x2A + 8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(tabA, sizeof tabA);
    sc.add(tabB, sizeof tabB);
    for (int i = 0; i < 3300; ++i) {        // cases past 3000 are not single-stepped: the long names (up to 0xFFF4) only there
        const bool big = i >= 3000;
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, tabA, sizeof tabA);
        lab::fill(c.rng, tabB, sizeof tabB);
        lab::putp(stream, 0, vt.slot);
        lab::putp(self, 0x15, stream);
        lab::putp(self, 0x5A, tabA);
        lab::putp(self, 0x4E, tabB);
        lab::put32(self, 0x56, c.rng.below(3));
        lab::put32(self, 0x4A, c.rng.below(3));
        for (int e = 0; e < 4; ++e) {
            const uint32_t pick = big ? c.rng.below(4) : 1 + c.rng.below(50);
            const uint16_t len = pick == 0 ? (uint16_t)0xFFF4 : (pick == 1 ? (uint16_t)0 : (pick == 2 ? (uint16_t)(c.rng.below(0xFFF5)) : (uint16_t)c.rng.below(big ? 64 : 12)));
            const uint16_t len2 = c.rng.below(8) == 0 ? len : (uint16_t)c.rng.below(big ? 64 : 12);
            memcpy(tabA + e * 0x2A + 0x18, &len, 2);
            memcpy(tabB + e * 0x2A + 0x18, &len2, 2);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005b46f0(self, nullptr); });
    }
}
