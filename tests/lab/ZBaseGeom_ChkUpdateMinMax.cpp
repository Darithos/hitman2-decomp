// Differential test: ZBaseGeom_ChkUpdateMinMax (0x005BBC50, __thiscall, no stack argument, plain RET): `r = (*[0x006643E8])(eng) ; return (r & ~0xFF) | (AL(r) == 0 && !([this+0x3C] & 0x40000))`.
// EAX keeps the upper 24 bits of the callee's EAX (only AL is written). The function-pointer cell 0x006643E8 (.rdata, value 0x0041CDC0) is driven two ways per case: pointed at a mock that logs
// ECX (= [sys+0x98]) and returns a random full EAX whose AL is zero half the time, or left at the REAL 0x0041CDC0 (`mov eax,[ecx+0xBB3] ; test ; setg al`), which then reads the sysif engine
// block; the cell is restored at the end. g_pSysInterface (0x006A8C64, read through the .rdata cell 0x006643D8) uses the sysif fixture. The control bit 0x40000 is driven both ways.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZBaseGeom_ChkUpdateMinMax.cpp"

namespace {
uint32_t __fastcall MMinMax(void* self, void*) {
    lab::rec(0x0041CDC0, self);
    const uint32_t r = lab::ret32();
    return (lab::ret32() & 1) ? (r & 0xFFFFFF00u) : r;
}
struct CellPatch {                                       // the function-pointer cell 0x006643E8 in the lab's private copy of the image
    uint32_t old;
    CellPatch() {
        DWORD prot;
        VirtualProtect((void*)0x006643E8, 4, PAGE_EXECUTE_READWRITE, &prot);
        memcpy(&old, (void*)0x006643E8, 4);
    }
    void set(uint32_t v) { memcpy((void*)0x006643E8, &v, 4); }
    ~CellPatch() { memcpy((void*)0x006643E8, &old, 4); }
};
} // namespace

LAB_TEST(0x005BBC50, 43, ZBaseGeom_ChkUpdateMinMax) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BBC50;
    CellPatch cell;
    lab::SysIf sys;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(4) == 0) lab::put32(sys.engine, 0xBB3, c.rng.below(3) == 0 ? 0u : 0x80000000u);   // real callee: <= 0 / > 0 / sign edge
        cell.set((c.rng.u32() & 1) ? (uint32_t)(uintptr_t)&MMinMax : cell.old);
        uint32_t ctl = lab::get32(self, 0x3C);
        ctl = (c.rng.u32() & 1) ? (ctl | 0x40000u) : (ctl & ~0x40000u);
        lab::put32(self, 0x3C, ctl);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBaseGeom_ChkUpdateMinMax(self, nullptr); });
    }
}
