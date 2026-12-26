// Differential test: FUN_0040f5b0 (0x0040F5B0) against the original code. __thiscall, one stack argument (RET 4: the library path); EAX = the module handle (found node's [+4] or the LoadLibraryA result).
// Mocks, none touches the real system: 0x005A0E90 (strrchr, cdecl: the library's own search), 0x00619070 (name compare, cdecl 2 args: logs hashes of both strings, returns 0 at the scripted call number),
// 0x004DFA10 (allocator, cdecl 1 arg: returns a block), IAT dword 0x0063B040 (KERNEL32!LoadLibraryA, stdcall, patched into the lab's copy of the image and restored), list object slots 18 (init iterator, writes
// the whole 12-byte stack local), 21 (next node: scripted nodes then 0) and 1 (append record: returns the record block + 4). The base name is copied into the allocator block (checked in the post-state).
// Cases: 0..3 nodes, match at node k or none, path with / without backslash.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0040f5b0.cpp"

namespace {
alignas(16) uint8_t T0f5b0_node[3][0x20], T0f5b0_names[3][0x20], T0f5b0_alloc[0x40], T0f5b0_rec[0x40];
uint32_t T0f5b0_calls21 = 0, T0f5b0_nodes = 0, T0f5b0_cmp = 0, T0f5b0_matchAt = 0;
uint32_t T0f5b0_hash(const char* s) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 0x60 && s[i]; ++i) h = (h ^ static_cast<uint8_t>(s[i])) * 16777619u;
    return h;
}
uint32_t __cdecl T0f5b0_Mstrrchr(uint32_t a, uint32_t ch) {
    const char* s = reinterpret_cast<const char*>(static_cast<uintptr_t>(a));
    lab::rec(0x005A0E90u, nullptr, T0f5b0_hash(s), ch);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(std::strrchr(s, static_cast<int>(ch & 0xFF))));
}
uint32_t __cdecl T0f5b0_Mcmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070u, nullptr, T0f5b0_hash(reinterpret_cast<const char*>(static_cast<uintptr_t>(a))), T0f5b0_hash(reinterpret_cast<const char*>(static_cast<uintptr_t>(b))));
    const uint32_t k = T0f5b0_cmp++;
    return (k == T0f5b0_matchAt) ? 0u : (lab::ret32() | 1u);
}
uint32_t __cdecl T0f5b0_Malloc(uint32_t n) { lab::rec(0x004DFA10u, nullptr, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(T0f5b0_alloc)); }
uint32_t __stdcall T0f5b0_MLoadLibraryA(uint32_t name) {
    lab::rec(0x0063B040u, nullptr, T0f5b0_hash(reinterpret_cast<const char*>(static_cast<uintptr_t>(name))));
    return lab::ret32();
}
void __fastcall T0f5b0_M18(void* self, void*, uint32_t it) {
    lab::rec(18u, self);
    for (int k = 0; k < 3; ++k) lab::put32(reinterpret_cast<void*>(static_cast<uintptr_t>(it)), 4 * k, lab::ret32());
}
void* __fastcall T0f5b0_M21(void* self, void*, uint32_t /*it*/) {
    lab::rec(21u, self);
    return (T0f5b0_calls21++ < T0f5b0_nodes) ? static_cast<void*>(T0f5b0_node[T0f5b0_calls21 - 1]) : nullptr;
}
void* __fastcall T0f5b0_M1(void* self, void*, uint32_t buf) { lab::rec(1u, self, buf); return T0f5b0_rec + 4; }
struct IatPatch {
    uintptr_t slot; uint32_t old;
    IatPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~IatPatch() { memcpy((void*)slot, &old, 4); }
};
} // namespace

LAB_TEST(0x0040F5B0, 220, FUN_0040f5b0) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);
    const Fn original = (Fn)0x0040F5B0;
    lab::CallMocks cm;
    cm.mock(0x005A0E90, (void*)&T0f5b0_Mstrrchr);
    cm.mock(0x00619070, (void*)&T0f5b0_Mcmp);
    cm.mock(0x004DFA10, (void*)&T0f5b0_Malloc);
    cm.sites({0x0040F5C0, 0x0040F5FA, 0x0040F630});
    if (!cm.ok()) c.fail("call mock setup failed");
    IatPatch patch(0x0063B040, (void*)&T0f5b0_MLoadLibraryA);
    alignas(16) static uint8_t self[0x20], list[0x20];
    alignas(16) static char path[0x40];
    static lab::MockVT vt;
    vt.set(18, (void*)&T0f5b0_M18);
    vt.set(21, (void*)&T0f5b0_M21);
    vt.set(1, (void*)&T0f5b0_M1);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sc.add(path, sizeof path);
    sc.add(T0f5b0_alloc, sizeof T0f5b0_alloc);
    sc.add(T0f5b0_rec, sizeof T0f5b0_rec);
    for (auto& n : T0f5b0_node) sc.add(n, sizeof n);
    for (auto& n : T0f5b0_names) sc.add(n, sizeof n);
    static const char alpha[] = {'a', 'b', 'Z', '.', '\\', '\\', '/', ':', '1', 'd', 'l'};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, T0f5b0_alloc, sizeof T0f5b0_alloc);
        lab::fill(c.rng, T0f5b0_rec, sizeof T0f5b0_rec);
        for (auto& n : T0f5b0_node) lab::fill(c.rng, n, sizeof n);
        for (int k = 0; k < 3; ++k) {
            for (uint32_t j = 0; j < 8; ++j) T0f5b0_names[k][j] = alpha[c.rng.below(sizeof alpha)];
            T0f5b0_names[k][8] = 0;
            lab::putp(T0f5b0_node[k], 0, T0f5b0_names[k]);
        }
        lab::putp(list, 0, vt.slot);
        lab::putp(self, 0xC, list);   // a null list pointer crashes the original itself (the load path dereferences it): not driven
        std::memset(path, 0x55, sizeof path);
        const uint32_t len = c.rng.below(20);
        for (uint32_t k = 0; k < len; ++k) path[k] = alpha[c.rng.below(sizeof alpha)];
        path[len] = 0;
        T0f5b0_nodes = c.rng.below(4);
        const uint32_t m = c.rng.below(5);
        T0f5b0_matchAt = (m < T0f5b0_nodes) ? m : 99;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { T0f5b0_calls21 = 0; T0f5b0_cmp = 0; return original(self, path); },
                  [&] { T0f5b0_calls21 = 0; T0f5b0_cmp = 0; return h2::impl::FUN_0040f5b0(self, nullptr, path); });
    }
}
