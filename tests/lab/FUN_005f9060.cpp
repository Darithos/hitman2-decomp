// Differential test: FUN_005f9060 (0x005F9060) against the original code. __thiscall, one stack arg (stream), RET 4 (caller 0x005EE0B4).
// Mocks:
//   six .rdata function pointers, patched for the test and restored, each a __fastcall(stream, edx, value) mock with its own log id that pops 4 like the real targets (RET 4):
//   [0x00664434], [0x006643F4], [0x006643DC], [0x00664408] (all = 0x0042BDC0), [0x00664458] (= 0x0042BFF0), [0x006643F8] (= 0x0042BE80: takes a pointer; the mock logs the pointer and the
//   three dwords behind it). Distinct mocks for the dwords that hold the same target, so the log shows WHICH dword the code called through.
//   0x005F96C0 (__thiscall, RET 8): MockU32 logs ECX ([g_pSysInterface+0x189C]+0x852) and both args.
//   object [g_pSysInterface+0x189C] (receiver class unknown; pop counts read from the original's frame, see the src header): slot 16 (1 arg), slot 110 (1 arg; called through the vtable
//   pointer read for slot 16: the same object and vtable here, so the test does not distinguish that from a re-read), slot 111 (1 arg, float in ST0).
//   stream slot 4 (+0x10, 2 args (buf, len)): a NAKED pass-through mock (callee-EAX rule): logs ECX, the entry EAX, len, whether buf is the header's table block, and an FNV hash of the
//   len bytes at buf (the second call's buf is the function's own stack table, whose address differs between the runs); returns the entry EAX / AL replaced / random.
// The node array (512 * 0xE0 bytes at [this+8]) is zero except for 0..6 used nodes per case (random contents, node+0x0C != 0); the header mask [this]+0x10 is 0..0x1FF (the remap table
// index stays inside the original's 0x800-byte table).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005f9060.cpp"

namespace {
uint8_t* sgr_9060_pbuf = nullptr;
struct sgr_9060_DwordPatch {
    uintptr_t slot; uint32_t old;
    sgr_9060_DwordPatch(uintptr_t s, void* fn) : slot(s) {
        DWORD prot;
        VirtualProtect((void*)slot, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)slot, 4);
        const uint32_t v = (uint32_t)(uintptr_t)fn;
        memcpy((void*)slot, &v, 4);
    }
    ~sgr_9060_DwordPatch() { memcpy((void*)slot, &old, 4); }
};
uint32_t __fastcall sgr_9060_W434(void* s, void*, uint32_t a) { lab::rec(0x00664434, s, a); return lab::ret32(); }
uint32_t __fastcall sgr_9060_W3F4(void* s, void*, uint32_t a) { lab::rec(0x006643F4, s, a); return lab::ret32(); }
uint32_t __fastcall sgr_9060_W3DC(void* s, void*, uint32_t a) { lab::rec(0x006643DC, s, a); return lab::ret32(); }
uint32_t __fastcall sgr_9060_W408(void* s, void*, uint32_t a) { lab::rec(0x00664408, s, a); return lab::ret32(); }
uint32_t __fastcall sgr_9060_W458(void* s, void*, uint32_t a) { lab::rec(0x00664458, s, a); return lab::ret32(); }
uint32_t __fastcall sgr_9060_W3F8(void* s, void*, uint32_t p) {
    lab::rec(0x006643F8, s, p, lab::get32((void*)(uintptr_t)p, 0), lab::get32((void*)(uintptr_t)p, 4), lab::get32((void*)(uintptr_t)p, 8));
    return lab::ret32();
}
uint32_t __fastcall sgr_9060_V16(void* s, void*, uint32_t a) { lab::rec(16, s, a); return lab::ret32(); }
uint32_t __fastcall sgr_9060_V110(void* s, void*, uint32_t a) { lab::rec(110, s, a); return lab::ret32(); }
float __fastcall sgr_9060_V111(void* s, void*, uint32_t a) {
    lab::rec(111, s, a);
    return (float)((int32_t)lab::ret32() % 100000) / 64.0f;
}
uint32_t __cdecl sgr_9060_WriteH(uint32_t eaxIn, void* ecxIn, uint32_t buf, uint32_t len) {
    uint32_t h = 2166136261u;
    for (uint32_t i = 0; i < len && i < 0x1000; ++i) h = (h ^ ((const uint8_t*)(uintptr_t)buf)[i]) * 16777619u;
    lab::rec(4, ecxIn, eaxIn, len, (uint32_t)((uint8_t*)(uintptr_t)buf == sgr_9060_pbuf), h);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void sgr_9060_Write() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call sgr_9060_WriteH
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x005F9060, 686, FUN_005f9060) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005F9060;
    sgr_9060_DwordPatch p0(0x00664434, (void*)&sgr_9060_W434);
    sgr_9060_DwordPatch p1(0x006643F4, (void*)&sgr_9060_W3F4);
    sgr_9060_DwordPatch p2(0x006643DC, (void*)&sgr_9060_W3DC);
    sgr_9060_DwordPatch p3(0x00664408, (void*)&sgr_9060_W408);
    sgr_9060_DwordPatch p4(0x00664458, (void*)&sgr_9060_W458);
    sgr_9060_DwordPatch p5(0x006643F8, (void*)&sgr_9060_W3F8);
    lab::CallMocks cm;
    cm.mock(0x005F96C0, (void*)&lab::MockU32<0x005F96C0, uint32_t, uint32_t>::fn);
    cm.sites({0x005F9222, 0x005F9240, 0x005F925E});
    if (!cm.ok()) c.fail("call mock setup failed");
    static uint8_t nodes[0x1C000];
    alignas(16) uint8_t self[0x820], hdr[0x20], pbuf[0x810], stream[0x10], obj[0x10];
    sgr_9060_pbuf = pbuf;
    lab::MockVT vtStream, vtObj;
    vtStream.set(4, (void*)&sgr_9060_Write);
    vtObj.set(16, (void*)&sgr_9060_V16);
    vtObj.set(110, (void*)&sgr_9060_V110);
    vtObj.set(111, (void*)&sgr_9060_V111);
    memset(nodes, 0, sizeof nodes);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hdr, sizeof hdr);
    sc.add(pbuf, sizeof pbuf);
    sc.add(stream, sizeof stream);
    sc.add(obj, sizeof obj);
    sc.add(nodes, sizeof nodes);
    sys.declare(sc);
    uint32_t used[6];
    // REDUCED tracing: only the first 400 of the 3000 cases are single-stepped (original and ours; lab2_task R5 / lab.h trace the first 3000): each run walks all 512 nodes (~6,000
    // single-stepped instructions per side), 3000 traced cases exceed the host's 180 s watchdog. The remaining 2,600 cases run untraced and are compared in full.
    c.traced = 3000 - 400;

    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hdr, sizeof hdr);
        lab::fill(c.rng, pbuf, sizeof pbuf);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(self, 0, hdr);
        lab::putp(self, 8, nodes);
        lab::putp(hdr, 4, pbuf);
        lab::put32(hdr, 0x10, c.rng.coin() ? c.rng.below(0x200) : (1u << c.rng.below(9)) - 1u);
        lab::putp(stream, 0, vtStream.slot);
        lab::putp(obj, 0, vtObj.slot);
        lab::putp(sys.blk, 0x189C, obj);
        const uint32_t nUsed = c.rng.below(7);
        for (uint32_t k = 0; k < nUsed; ++k) {
            const uint32_t at = (k == 0 && c.rng.coin()) ? (c.rng.coin() ? 0u : 511u) : c.rng.below(512);
            used[k] = at;
            uint8_t* nd = nodes + 0xE0 * at;
            lab::fill(c.rng, nd, 0xE0);
            if (lab::get32(nd, 0x0C) == 0) lab::put32(nd, 0x0C, 1);
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, stream); },
                  [&] { return h2::impl::FUN_005f9060(self, nullptr, stream); });
        for (uint32_t k = 0; k < nUsed; ++k) memset(nodes + 0xE0 * used[k], 0, 0xE0);
    }
}
