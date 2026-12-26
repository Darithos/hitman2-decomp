// Differential test: CreateNewSuit (0x005275C0; hm in ECX, no stack argument, plain RET) against the original. Global fixture: g_pSysInterface (lab::SysIf, engine).
// Direct callees mocked (arity from each callee's RET n): 0x00424310 GeomPtrToRef (ECX = engine, RET 4 via its tail jump to 0x004283E0; on some calls it swaps
// the part object's vtable: the original reads that vtable BEFORE the second call), 0x00422270 (ECX = engine, RET 0, returns the com mock), 0x0040D7D0
// (ECX = the handle, RET 0, returns the control mock), 0x004CC1F0 CreateBundle (ECX = control, RET 12, returns the bundle or 0), 0x005BBD20 / 0x005BEEF0
// (ECX = [b+8], RET 4), 0x005BBFA0 (ECX = [b+8], RET 8); those three sometimes move b+8 to the other geom block (the original re-reads it).
// Virtual: hm slot 33 (RET 8: fills mat (36 bytes) and pos), com slot 34 (RET 8: logs *p, writes the handle), bundle slots 32 (RET 8), 12 (RET 0), 48 (RET 4),
// 34 (RET 4), 58 (RET 4: the part or 0); part slot 33 (RET 4): a NAKED pass-through mock that sometimes returns its entry EAX or only AL written.
// Stack buffers are logged by content (never by address).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CreateNewSuit.cpp"

namespace {
alignas(16) uint8_t g_hm_5275c0[0x1200];
alignas(16) uint8_t g_com_5275c0[0x20];
alignas(16) uint8_t g_ctl_5275c0[0x20];
alignas(16) uint8_t g_b_5275c0[0x20];
alignas(16) uint8_t g_geo_5275c0[2][0x40];
alignas(16) uint8_t g_part_5275c0[0x20];
void* g_partvt2_5275c0 = nullptr;
uint32_t g_out_5275c0 = 0;

void LogBytes_5275c0(const void* p, unsigned n) { for (unsigned i = 0; i < n; ++i) lab::g_env.log.push_back(static_cast<const uint8_t*>(p)[i]); }
void FillBytes_5275c0(void* p, unsigned n) { for (unsigned i = 0; i < n; i += 4) lab::put32(p, i, lab::ret32()); }
void MoveGeom_5275c0() { const uint32_t r = lab::ret32(); if ((r & 3) == 0) lab::putp(g_b_5275c0, 8, g_geo_5275c0[(r >> 2) & 1]); }

uint32_t __fastcall MH33_5275c0(void* self, void*, void* mat, void* pos) { lab::rec(33, self); FillBytes_5275c0(mat, 36); FillBytes_5275c0(pos, 12); return lab::ret32(); }
uint32_t __fastcall MRef_5275c0(void* self, void*, uint32_t g) {
    lab::rec(0x00424310, self, g);
    if ((lab::ret32() & 3) == 0) lab::putp(g_part_5275c0, 0, g_partvt2_5275c0);
    return lab::ret32();
}
void* __fastcall MCom_5275c0(void* self, void*) { lab::rec(0x00422270, self); return g_com_5275c0; }
uint32_t __fastcall MC34_5275c0(void* self, void*, uint32_t name, uint32_t* p) { lab::rec(34, self, name, *p); *p = lab::ret32(); return lab::ret32(); }
void* __fastcall MCtl_5275c0(void* self, void*) { lab::rec(0x0040D7D0, self); return g_ctl_5275c0; }
void* __fastcall MCreate_5275c0(void* self, void*, void* mat, void* pos, uint32_t ref) {
    lab::rec(0x004CC1F0, self, ref); LogBytes_5275c0(mat, 36); LogBytes_5275c0(pos, 12);
    FillBytes_5275c0(mat, 36); FillBytes_5275c0(pos, 12);
    return (lab::ret32() % 5) == 0 ? nullptr : (void*)g_b_5275c0;
}
uint32_t __fastcall MB32_5275c0(void* self, void*, void* mat, void* pos) { lab::rec(32, self); LogBytes_5275c0(mat, 36); LogBytes_5275c0(pos, 12); return lab::ret32(); }
uint32_t __fastcall MB34_5275c0(void* self, void*, void* pos) { lab::rec(0x3434, self); LogBytes_5275c0(pos, 12); return lab::ret32(); }
void* __fastcall MB58_5275c0(void* self, void*, uint32_t name) { lab::rec(58, self, name); return (lab::ret32() % 4) == 0 ? nullptr : (void*)g_part_5275c0; }
uint32_t __fastcall MGeo1_5275c0(void* self, void*, uint32_t a) { lab::rec(0x005BBD20, self, a); MoveGeom_5275c0(); return lab::ret32(); }
uint32_t __fastcall MGeo2_5275c0(void* self, void*, uint32_t a) { lab::rec(0x005BEEF0, self, a); MoveGeom_5275c0(); return lab::ret32(); }
uint32_t __fastcall MGeo3_5275c0(void* self, void*, uint32_t a, uint32_t b) { lab::rec(0x005BBFA0, self, a, b); MoveGeom_5275c0(); return lab::ret32(); }

void __cdecl HP33_5275c0(uint32_t tag, void* ecxIn, uint32_t eaxIn, uint32_t a) {
    lab::rec(tag, ecxIn, a);
    switch (lab::ret32() % 3) {
        case 0: g_out_5275c0 = eaxIn; break;
        case 1: g_out_5275c0 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        default: g_out_5275c0 = lab::ret32(); break;
    }
}
__declspec(naked) void MP33_5275c0() {      // thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 33
        call HP33_5275c0
        add  esp, 16
        mov  eax, dword ptr [g_out_5275c0]
        ret  4
    }
}
__declspec(naked) void MP33b_5275c0() {     // the same slot in the swapped vtable (logged with another tag)
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        push 3333h
        call HP33_5275c0
        add  esp, 16
        mov  eax, dword ptr [g_out_5275c0]
        ret  4
    }
}
} // namespace

LAB_TEST(0x005275C0, 304, CreateNewSuit) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005275C0;
    lab::MockVT hmvt, comvt, bvt, partvt, partvt2;
    hmvt.set(33, (void*)&MH33_5275c0);
    comvt.set(34, (void*)&MC34_5275c0);
    bvt.set(32, (void*)&MB32_5275c0);
    bvt.set(12, (void*)&lab::MockU32<12>::fn);
    bvt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    bvt.set(34, (void*)&MB34_5275c0);
    bvt.set(58, (void*)&MB58_5275c0);
    partvt.set(33, (void*)&MP33_5275c0);
    partvt2.set(33, (void*)&MP33b_5275c0);
    g_partvt2_5275c0 = partvt2.slot;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_hm_5275c0, sizeof g_hm_5275c0);
    sc.add(g_com_5275c0, sizeof g_com_5275c0);
    sc.add(g_ctl_5275c0, sizeof g_ctl_5275c0);
    sc.add(g_b_5275c0, sizeof g_b_5275c0);
    sc.add(g_geo_5275c0, sizeof g_geo_5275c0);
    sc.add(g_part_5275c0, sizeof g_part_5275c0);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&MRef_5275c0);
    cm.mock(0x00422270, (void*)&MCom_5275c0);
    cm.mock(0x0040D7D0, (void*)&MCtl_5275c0);
    cm.mock(0x004CC1F0, (void*)&MCreate_5275c0);
    cm.mock(0x005BBD20, (void*)&MGeo1_5275c0);
    cm.mock(0x005BEEF0, (void*)&MGeo2_5275c0);
    cm.mock(0x005BBFA0, (void*)&MGeo3_5275c0);
    cm.sites({0x005275ED, 0x00527600, 0x00527625, 0x00527637, 0x00527666, 0x00527670, 0x00527688, 0x005276DB});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, g_hm_5275c0, sizeof g_hm_5275c0);
        lab::fill(c.rng, g_com_5275c0, sizeof g_com_5275c0);
        lab::fill(c.rng, g_ctl_5275c0, sizeof g_ctl_5275c0);
        lab::fill(c.rng, g_b_5275c0, sizeof g_b_5275c0);
        lab::fill(c.rng, g_geo_5275c0, sizeof g_geo_5275c0);
        lab::fill(c.rng, g_part_5275c0, sizeof g_part_5275c0);
        sys.fill(c.rng);
        lab::putp(g_hm_5275c0, 0, hmvt.slot);
        lab::putp(g_com_5275c0, 0, comvt.slot);
        lab::putp(g_b_5275c0, 0, bvt.slot);
        lab::putp(g_b_5275c0, 8, g_geo_5275c0[i & 1]);
        lab::putp(g_part_5275c0, 0, partvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_hm_5275c0); }, [&] { return h2::impl::CreateNewSuit(g_hm_5275c0, nullptr); });
    }
}
