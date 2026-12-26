// Differential test: ZTreeGroup_vf196 (0x004566F0) against the original code. Lab v2:
//   * this.vf197() is a vtable mock that scribbles over the five slots at this+0x5D..+0x70 (so the stores must come AFTER that call),
//   * the four direct calls are call mocks: 0x004DFA10 (__cdecl, one stack arg popped by the caller: the allocator, hands out pool blocks or null),
//     0x005C8D80 and 0x005C9130 (__thiscall, one stack arg; they write into the new object like the real ones do) and
//   * the call through the NEW object's own vtable (0x006465D0, slot 5 = address 0x006465E4 in the lab's private image copy) is mocked by patching that vtable entry.
// The stream is built in the layout the original reads (size dword, 4 dwords of header, 3 unused dwords, payload rounded up to 16; a zero size is a 16-byte record).
// The 12-byte vector passed to 0x005C9130 lives in the original's frame, so the mock logs its CONTENT. The result in EAX (the stream position after 5 records) is compared in full.
//
// Allocation failure: the original then runs the rest of the loop on `this` = 0 and dies with an access violation at address 0x10 (`mov [edi+0x10],edx`), which cannot be
// reproduced (the NULL page cannot be mapped on Windows 10+). To still execute `xor edi,edi` the test traces the ORIGINAL ALONE on a few such iterations with a vectored
// handler that skips the two faulting instructions (0x00456767: the store; 0x00456775: the vtable load, emulated as edx = 0x006465D0). The reimplementation mirrors the
// original there (same stores through a null pointer, i.e. the same access violation in the game) and is not run on those iterations.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf196.cpp"

namespace {
alignas(16) uint8_t g_self[0xA0];
alignas(16) uint8_t g_src[0x400];
alignas(16) uint8_t g_pool[6][0x30];
int g_nAlloc = 0;
int g_nullAt = -1;                                   // the allocation call (0-based) that fails; -1 = none
volatile bool g_armed = false;                       // VEH active (original alone, allocation failure path)

uint32_t __cdecl AllocMock(uint32_t n) {             // plain RET: the original does `add esp, 4` itself
    lab::rec(0x004DFA10, nullptr, n);
    lab::ret32();
    const int k = g_nAlloc++;
    if (k == g_nullAt) return 0;
    return (uint32_t)(uintptr_t)g_pool[k];
}
// 0x005C8D80(obj, data): the real one stores the data pointer and a float into obj+0x14 / +0x10 and tail-calls 0x005C9130
uint32_t __fastcall Init5C8D80(void* self, void*, uint32_t data) {
    lab::rec(0x005C8D80, self, data);
    if (self) lab::g_env.log.push_back(lab::get32(self, 0));                       // the vtable word is stored BEFORE this call
    const uint32_t a = lab::ret32(), b = lab::ret32();
    if (self) { lab::put32(self, 0x14, a); lab::put32(self, 0x10, b); }
    return lab::ret32();
}
// 0x005C9130(obj, vec3*): copies three dwords into obj+4..+0xC; logs the vector's content (it lives on the caller's stack)
uint32_t __fastcall Set5C9130(void* self, void*, const uint32_t* vec) {
    lab::rec(0x005C9130, self, vec[0], vec[1], vec[2]);
    if (self) lab::g_env.log.push_back(lab::get32(self, 0x10));                    // v0 is stored BEFORE this call
    const uint32_t a = lab::ret32(), b = lab::ret32(), d = lab::ret32();
    if (self) { lab::put32(self, 4, a); lab::put32(self, 8, b); lab::put32(self, 0xC, d); }
    return lab::ret32();
}
uint32_t __fastcall Slot5(void* self, void*, uint32_t arg) {   // the new object's vf5(0x00413E20), RET 4
    lab::rec(5, self, arg);
    for (int k = 0; k < 20; ++k) lab::g_env.log.push_back(g_self[0x5D + k]);       // the slot is stored BEFORE this call
    return lab::ret32();
}
uint32_t __fastcall Slot197(void* self, void*) {               // this.vf197(): rewrites the five slots
    lab::rec(197, self);
    for (int k = 0; k < 20; ++k) g_self[0x5D + k] = (uint8_t)lab::ret32();
    return lab::ret32();
}

LONG CALLBACK NullAllocVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* cx = e->ContextRecord;
    if (cx->Eip == 0x00456767) { cx->Eip = 0x0045676A; return EXCEPTION_CONTINUE_EXECUTION; }                      // mov [edi+0x10],edx with edi = 0
    if (cx->Eip == 0x00456775) { cx->Edx = 0x006465D0; cx->Eip = 0x00456777; return EXCEPTION_CONTINUE_EXECUTION; } // mov edx,[edi] with edi = 0
    return EXCEPTION_CONTINUE_SEARCH;
}

struct VtPatch {                                     // vtable 0x006465D0 slot 5 -> mock (restored on destruction)
    uint32_t* at = (uint32_t*)0x006465E4;
    uint32_t old = 0;
    explicit VtPatch(void* fn) {
        DWORD prot;
        VirtualProtect(at, 4, PAGE_READWRITE, &prot);
        old = *at; *at = (uint32_t)(uintptr_t)fn;
        VirtualProtect(at, 4, prot, &prot);
    }
    ~VtPatch() { DWORD prot; VirtualProtect(at, 4, PAGE_READWRITE, &prot); *at = old; VirtualProtect(at, 4, prot, &prot); }
};
}

LAB_TEST(0x004566F0, 192, ZTreeGroup_vf196) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004566F0;
    lab::MockVT vt;
    vt.set(197, (void*)&Slot197);
    VtPatch patch((void*)&Slot5);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&AllocMock);
    cm.mock(0x005C8D80, (void*)&Init5C8D80);
    cm.mock(0x005C9130, (void*)&Set5C9130);
    cm.sites({0x0045673C, 0x00456757, 0x0045676A});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, NullAllocVeh);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_src, sizeof g_src);
    for (auto& p : g_pool) sc.add(p, sizeof p);
    static const uint32_t kSizes[] = {1, 2, 15, 16, 17, 31, 32, 33, 0x30, 0x40, 0xFFFFFFF1u, 0xFFFFFFFFu};
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_src, sizeof g_src);
        for (auto& p : g_pool) lab::fill(c.rng, p, sizeof p);
        lab::putp(g_self, 0, vt.slot);
        // five records
        uint32_t off = 0;
        int nonzero = 0;
        for (int r = 0; r < 5; ++r) {
            uint32_t size = 0;
            if (c.rng.below(4) != 0) size = c.rng.below(3) == 0 ? kSizes[c.rng.below(sizeof kSizes / sizeof kSizes[0])] : 1 + c.rng.below(0x40);
            lab::put32(g_src, off, size);
            if (size == 0) { off += 0x10; continue; }
            ++nonzero;
            off += 0x20 + ((size + 0xF) & 0xFFFFFFF0u);
        }
        g_nullAt = -1;
        const uint32_t seed = c.rng.u32();
        void* const src = g_src;
        // allocation failure on iterations 5, 45, 85, ...: only the original runs (see the header)
        if (i < 2400 && i % 40 == 5 && nonzero > 0) {
            g_nullAt = (int)c.rng.below((uint32_t)nonzero);
            sc.save();
            lab::g_env.reset(seed);
            g_nAlloc = 0;
            g_armed = true;
            lab::Orig(c, [&] { return original(g_self, src); });
            g_armed = false;
            sc.restore();
            ++c.cases;
            continue;
        }
        lab::Both(c, sc, seed, [&] { g_nAlloc = 0; return original(g_self, src); },
                  [&] { g_nAlloc = 0; return h2::impl::ZTreeGroup_vf196(g_self, nullptr, (uint32_t)(uintptr_t)src); });
    }
    RemoveVectoredExceptionHandler(veh);
}
