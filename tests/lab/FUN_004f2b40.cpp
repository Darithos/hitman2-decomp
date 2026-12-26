// Differential test: FUN_004f2b40 (0x004F2B40, __thiscall(this, save), RET 4). The ZSaveGame operator<< callees are mocked thiscall RET 4 (arity from their RET 4;
// they log ECX and the argument and return a scripted full EAX, which the chained calls use as their receiver): 0x0042BDC0 (dword), 0x0042BE00 (bool, zero-extended
// byte), 0x0042BE80 (vector pointer), 0x0042BEC0 (matrix pointer). GeomPtrToRef 0x00424310 (thiscall RET 4) logs ECX (g_pSysInterface->0x98) and the pointer.
// EAX compared in full (AL = 1 over the last 0x0042BE00 result); this->0x08 (bit 0x40 cleared) in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004f2b40.cpp"

namespace {
alignas(16) uint8_t uma2b40_self[0x1C0], uma2b40_save[0x10], uma2b40_sys[0xA0];
uint32_t __fastcall uma2b40_Dw(void* self, void*, uint32_t v) { lab::rec(0x0042BDC0u, self, v); return lab::ret32(); }
uint32_t __fastcall uma2b40_Bool(void* self, void*, uint32_t v) { lab::rec(0x0042BE00u, self, v); return lab::ret32(); }
uint32_t __fastcall uma2b40_Vec(void* self, void*, uint32_t p) { lab::rec(0x0042BE80u, self, p); return lab::ret32(); }
uint32_t __fastcall uma2b40_Mat(void* self, void*, uint32_t p) { lab::rec(0x0042BEC0u, self, p); return lab::ret32(); }
uint32_t __fastcall uma2b40_Geom(void* self, void*, uint32_t p) { lab::rec(0x00424310u, self, p); return lab::ret32(); }
} // namespace

LAB_TEST(0x004F2B40, 662, FUN_004f2b40) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F2B40;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&uma2b40_Dw);
    cm.mock(0x0042BE00, (void*)&uma2b40_Bool);
    cm.mock(0x0042BE80, (void*)&uma2b40_Vec);
    cm.mock(0x0042BEC0, (void*)&uma2b40_Mat);
    cm.mock(0x00424310, (void*)&uma2b40_Geom);
    cm.sites({0x004F2B5A, 0x004F2B68, 0x004F2B76, 0x004F2B84, 0x004F2B92, 0x004F2BA0, 0x004F2BAE, 0x004F2BC3, 0x004F2BCA, 0x004F2BDF, 0x004F2BE6,
              0x004F2BFB, 0x004F2C02, 0x004F2C10, 0x004F2C22, 0x004F2C34, 0x004F2C49, 0x004F2C50, 0x004F2C5E, 0x004F2C6C, 0x004F2C7A, 0x004F2C88,
              0x004F2C96, 0x004F2CA4, 0x004F2CBC, 0x004F2CC4, 0x004F2CD2, 0x004F2CEE, 0x004F2CF5, 0x004F2CFC, 0x004F2D0E, 0x004F2D1C, 0x004F2D2A,
              0x004F2D3A, 0x004F2D4A, 0x004F2D5A, 0x004F2D6A, 0x004F2D7A, 0x004F2D8A, 0x004F2D9A, 0x004F2DAA, 0x004F2DBA, 0x004F2DCA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(uma2b40_self, sizeof uma2b40_self);
    sc.add(uma2b40_save, sizeof uma2b40_save);
    sc.globalPtr(0x006A8C64, uma2b40_sys, sizeof uma2b40_sys);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, uma2b40_self, sizeof uma2b40_self);
        lab::fill(c.rng, uma2b40_save, sizeof uma2b40_save);
        lab::fill(c.rng, uma2b40_sys, sizeof uma2b40_sys);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(uma2b40_self, uma2b40_save); },
                  [&] { return h2::impl::FUN_004f2b40(uma2b40_self, nullptr, uma2b40_save); });
    }
}
