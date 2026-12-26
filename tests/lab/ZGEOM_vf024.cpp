// Differential test: ZGEOM_vf024 (0x0043BF30), an EH-framed name-list registration with x87, string scans and a lot of virtual calls. All callees are mocked:
//   this (block, vtable slot 17), g_pSysMem (0x006A8C58, global pointer: vtable slot 2 returns the container block), the container block `cont` (vtable slot 1 = naked pass-through that
//   returns the node block or its entry EAX = this[0x10], slot 5 = naked pass-through returning its entry EAX or a scripted value), the id container `idc` (slot 1), the iterated `list`
//   (slot 18 = iterator reset that writes the WHOLE local room - 0x18 bytes for the first scan, 0xC for the second - with scripted bytes plus the number of elements to deliver in dword 0;
//   slot 21 = naked next(): logs a hash of the buffer, decrements the counter in the buffer, returns an element pointer, or (half of the time) its entry EAX = &buf, or 0 at the end).
//   Direct calls: 0x005ADE50 (site 0x0043BF9E, RET 8), 0x004DFA10 (sites 0x0043BFCA, 0x0043BFD4, __cdecl: first call = name buffer, second = the id container block or NULL),
//   0x005AEDD0 (site 0x0043BFF2, naked: returns its entry EAX, which the original sets = ECX).
// g_pSysInterface via the SysIf fixture (the int at +0x38 is random: FILD), the .data string 0x006A537C (name == NULL) is a declared global with a NUL placed at a random position.
// Paths NOT driven (page 0 cannot be mapped; the original faults, see the header of the .cpp): vf2 returning NULL, the first allocation NULL, the second allocation NULL together with a
// non-empty list. The second allocation being NULL with an empty list IS driven. x87 constants are the real .rdata ones; run at FNLAB_PC=24/53/64.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf024.cpp"

namespace {
alignas(16) uint8_t g_self[0x40], g_S[0x40], g_cont[0x40], g_idc[0x40], g_node[0x40], g_list[0x40], g_mem[0x40], g_nameBuf[0x80], g_name[0x80];
alignas(16) uint8_t g_elems[4][0x10];
lab::MockVT g_vtSelf, g_vtMem, g_vtCont, g_vtIdc, g_vtList;
int g_alloc = 0, g_phase = 0;
bool g_allocNull2 = false;
int g_n1 = 0, g_n2 = 0;

uint32_t hashBytes(const uint8_t* p, unsigned n) { uint32_t h = 2166136261u; for (unsigned i = 0; i < n; ++i) h = (h ^ p[i]) * 16777619u; return h; }

// ---- cont vf1 (1 stack arg): node block or entry EAX
uint32_t __cdecl ContVf1Impl(uint32_t eaxIn, uint32_t self, uint32_t a1) {
    lab::rec(1001u, (const void*)(uintptr_t)self, a1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : (uint32_t)(uintptr_t)g_node;
}
__declspec(naked) void ContVf1Mock() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               call ContVf1Impl
                                               add  esp, 12
                                               ret  4 } }
// ---- cont vf5 (no args)
uint32_t __cdecl ContVf5Impl(uint32_t eaxIn, uint32_t self) {
    lab::rec(1005u, (const void*)(uintptr_t)self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void ContVf5Mock() { __asm { push ecx
                                               push eax
                                               call ContVf5Impl
                                               add  esp, 8
                                               ret } }
// ---- list vf18 (1 stack arg: the iterator buffer on the stack)
void __fastcall ListVf18(void* self, void*, uint8_t* buf) {
    lab::rec(18u, self);
    ++g_phase;
    const unsigned room = (g_phase == 1) ? 0x18u : 0xCu;
    for (unsigned i = 0; i < room; ++i) buf[i] = (uint8_t)lab::ret32();
    lab::put32(buf, 0, (uint32_t)(g_phase == 1 ? g_n1 : g_n2));
}
// ---- list vf21: next element
uint32_t __cdecl ListVf21Impl(uint32_t eaxIn, uint32_t self, uint8_t* buf) {
    const unsigned room = (g_phase <= 1) ? 0x18u : 0xCu;
    lab::rec(21u, (const void*)(uintptr_t)self, hashBytes(buf, room));
    const uint32_t rem = lab::get32(buf, 0);
    if (rem == 0) return 0u;
    lab::put32(buf, 0, rem - 1);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : (uint32_t)(uintptr_t)g_elems[(rem - 1) & 3];
}
__declspec(naked) void ListVf21Mock() { __asm { push dword ptr [esp + 4]
                                                push ecx
                                                push eax
                                                call ListVf21Impl
                                                add  esp, 12
                                                ret  4 } }
// ---- direct calls
uint32_t __cdecl AllocMock(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const int k = g_alloc++;
    if (k == 0) return (uint32_t)(uintptr_t)g_nameBuf;
    return g_allocNull2 ? 0u : (uint32_t)(uintptr_t)g_idc;
}
uint32_t __cdecl IdcCtorImpl(uint32_t eaxIn, uint32_t self, uint32_t a, uint32_t b) {
    lab::rec(0x005AEDD0u, (const void*)(uintptr_t)self, a, b);
    (void)lab::ret32();
    return eaxIn;
}
__declspec(naked) void IdcCtorMock() { __asm { push dword ptr [esp + 8]
                                               push dword ptr [esp + 8]
                                               push ecx
                                               push eax
                                               call IdcCtorImpl
                                               add  esp, 16
                                               ret  8 } }
} // namespace

LAB_TEST(0x0043BF30, 432, ZGEOM_vf024) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, void*);
    const Fn original = (Fn)0x0043BF30;
    lab::CallMocks cm;
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&AllocMock);
    cm.mock(0x005AEDD0, (void*)&IdcCtorMock);
    cm.sites({0x0043BF9E, 0x0043BFCA, 0x0043BFD4, 0x0043BFF2});
    if (!cm.ok()) c.fail("call mock setup failed");
    g_vtSelf.set(17, (void*)&lab::MockVoid<17>::fn);
    g_vtMem.set(2, (void*)&lab::MockU32<2, uint32_t>::fn);          // replaced below: returns the container block
    g_vtCont.set(1, (void*)&ContVf1Mock);
    g_vtCont.set(5, (void*)&ContVf5Mock);
    g_vtIdc.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    g_vtList.set(18, (void*)&ListVf18);
    g_vtList.set(21, (void*)&ListVf21Mock);
    struct MemAlloc { static uint32_t __fastcall fn(void* self, void*, uint32_t n) { lab::rec(2002u, self, n); (void)lab::ret32(); return (uint32_t)(uintptr_t)g_cont; } };
    g_vtMem.set(2, (void*)&MemAlloc::fn);

    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self); sc.add(g_S, sizeof g_S); sc.add(g_cont, sizeof g_cont); sc.add(g_idc, sizeof g_idc); sc.add(g_node, sizeof g_node);
    sc.add(g_list, sizeof g_list); sc.add(g_nameBuf, sizeof g_nameBuf); sc.add(g_name, sizeof g_name);
    sc.add(g_elems, sizeof g_elems);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, g_mem, sizeof g_mem);
    sc.global(0x006A537C, 0x40);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self); lab::fill(c.rng, g_S, sizeof g_S); lab::fill(c.rng, g_cont, sizeof g_cont); lab::fill(c.rng, g_idc, sizeof g_idc);
        lab::fill(c.rng, g_node, sizeof g_node); lab::fill(c.rng, g_list, sizeof g_list); lab::fill(c.rng, g_nameBuf, sizeof g_nameBuf);
        lab::fill(c.rng, g_name, sizeof g_name); lab::fill(c.rng, g_mem, sizeof g_mem);
        lab::fill(c.rng, g_elems, sizeof g_elems);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(g_self, 0, g_vtSelf.slot); lab::putp(g_self, 0x10, g_S);
        lab::putp(g_mem, 0, g_vtMem.slot);
        lab::putp(g_cont, 0, g_vtCont.slot);
        lab::putp(g_idc, 0, g_vtIdc.slot);
        lab::putp(g_list, 0, g_vtList.slot);
        const bool preset = c.rng.coin();
        lab::put32(g_S, 0x14, preset ? (uint32_t)(uintptr_t)g_cont : 0u);
        // names: NUL at a random position (0, 1, a few, up to 0x3F), the .data string likewise
        const unsigned nl = (c.rng.below(4) == 0) ? c.rng.below(2) : c.rng.below(0x3F);
        g_name[nl] = 0;
        const unsigned gl = c.rng.below(0x3F);
        uint8_t* gs = (uint8_t*)(uintptr_t)0x006A537C;
        gs[gl] = 0;
        const bool nameNull = (c.rng.below(5) == 0);
        const bool listNull = (c.rng.below(4) == 0);
        g_allocNull2 = (c.rng.below(5) == 0);
        g_n1 = (int)c.rng.below(4);
        g_n2 = g_allocNull2 ? 0 : (int)c.rng.below(4);
        // element values: special edi values (0, 1, 0xFFFFFFFF, random)
        for (int e = 0; e < 4; ++e) {
            const uint32_t k = c.rng.below(5);
            lab::put32(g_elems[e], 4, k == 0 ? 0u : k == 1 ? 1u : k == 2 ? 0xFFFFFFFFu : k == 3 ? 0x80000000u : c.rng.u32());
        }
        const uint32_t sel = c.rng.below(8);
        if (sel == 0) lab::put32(sys.blk, 0x38, 0u);
        else if (sel == 1) lab::put32(sys.blk, 0x38, 0x80000000u);
        else if (sel == 2) lab::put32(sys.blk, 0x38, 1u);
        const char* nm = nameNull ? nullptr : (const char*)g_name;
        void* lst = listNull ? nullptr : (void*)g_list;
        lab::Both(c, sc, c.rng.u32(),
                  [&] { g_alloc = 0; g_phase = 0; return original(g_self, nm, lst); },
                  [&] { g_alloc = 0; g_phase = 0; return h2::impl::ZGEOM_vf024(g_self, nullptr, nm, lst); });
    }
}
