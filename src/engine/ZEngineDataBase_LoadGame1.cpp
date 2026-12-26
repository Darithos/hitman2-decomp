// ZEngineDataBase::LoadGame1 -- 0x0041C8A0 -- when the system interface holds a saved-game buffer (g_pSysInterface+0x18A8), open a stream over it on the stack, read the engine's
// flags and com values from it, tell the system interface and destroy the stream.
//
//   uint32_t __thiscall ZEngineDataBase_LoadGame1(ZEngineDataBase* this);   // plain RET; EAX = sys (no buffer) or the result of the stream destructor 0x0042B7D0
//
//   sys = [0x006A8C64];                                          // g_pSysInterface (POINTER, unchecked)   [read 1]
//   if (sys[0x18A8] == 0) return sys;                            // `jz` to the epilogue: EAX = the system-interface pointer (what `mov eax,[0x006A8C64]` loaded)
//   uint8_t frame[0x7554];                                       // the original's `__alloca_probe(0x7554)` area: stream object at [0..0x24), its buffer at [0x24..0x7554) (0x7530 bytes)
//   0x0042B790(frame /*ECX*/, frame + 0x24, 0x7530);             // stream constructor, RET 8 (args: buffer, size)
//   0x0042B800(frame, [0x006A8C64]->0x18A8 /*re-read: global AND field*/, 2);        // RET 8   [read 2]
//   0x0042B9B0(frame, 1, 4);                                     // RET 8 (`push 4; push 1`)
//   0x0042B9D0(frame, 1);                                        // `push 1`, ECX = frame; RET 4 (the callee does `ret 4` in its tail 0x0042B9E0; the scan lists no RET n)
//   this[0xBAA] = 1;                                             // byte store, BEFORE the next call
//   0x0042BE20(frame, this + 0xB9C);  0x0042BDE0(frame, this + 0xB9D);  0x0042BDE0(frame, this + 0x5D27);  0x0042BE20(frame, this + 0xB98);     // each RET 4
//   [0x006A8C64].vf1(frame);                                     // slot 1 (+4), ECX = sys, 1 stack arg (RET 4, 0x00413F30); [0x006A8C64] re-read   [read 3]
//   0x0041CC20(this, frame);                                     // LoadComVals, RET 4
//   0x00420BC0(this, frame);                                     // RET 4
//   o = [0x006A8C64].vf26();  o.vf24();                          // slot 26 (+0x68, RET 0) then slot 24 (+0x60) of its result, no arguments; [0x006A8C64] re-read   [read 4]
//   return 0x0042B7D0(frame);                                    // stream destructor (RET 0); EAX = ITS result (`mov [ecx],vtbl; jmp 0x42B7E0`: EAX = 0 or the result of the free it calls)
//
// NOT REPRODUCED (not observable): the MSVC 6 exception frame (push -1 / handler 0x0062B48B / fs:[0], trylevel 0 while the stream lives): only an exception inside a callee would run its
// unwinder (the destructor); the CRT stack probe is the compiler's own for the 0x7554-byte local. R2: `frame` has the size of the original's frame (0x7554), so callees that fill the whole
// stream region (the lab mocks do, on some cases) stay inside it. Callee-EAX: 0x0042B7D0 writes all of EAX on every path (audit_callee_eax: not leaky), so a plain call keeps its result.
// UNCHECKED by the lab: the real code of the callees (all mocked), the class of the object returned by slot 26 (slot 24 assumed RET 0), and what an exception does.
// Verified in the function lab (tests/lab/ZEngineDataBase_LoadGame1.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZEngineDataBase_LoadGame1(void* self, void* /*edx*/) {
    const void* const sys0 = h2::gp(0x006A8C64);
    if (h2::rd<uint32_t>(sys0, 0x18A8) == 0) return A(sys0);
    uint8_t frame[0x7554];
    h2::callThis<uint32_t>(0x0042B790, frame, A(frame + 0x24), 0x7530u);
    const uint32_t buf = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x18A8);
    h2::callThis<uint32_t>(0x0042B800, frame, buf, 2u);
    h2::callThis<uint32_t>(0x0042B9B0, frame, 1u, 4u);
    h2::callThis<uint32_t>(0x0042B9D0, frame, 1u);
    h2::wr<uint8_t>(self, 0xBAA, 1);
    h2::callThis<uint32_t>(0x0042BE20, frame, A(self) + 0xB9Cu);
    h2::callThis<uint32_t>(0x0042BDE0, frame, A(self) + 0xB9Du);
    h2::callThis<uint32_t>(0x0042BDE0, frame, A(self) + 0x5D27u);
    h2::callThis<uint32_t>(0x0042BE20, frame, A(self) + 0xB98u);
    h2::vcall<uint32_t>(h2::gp(0x006A8C64), 1, A(frame));
    h2::callThis<uint32_t>(0x0041CC20, self, A(frame));
    h2::callThis<uint32_t>(0x00420BC0, self, A(frame));
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(h2::gp(0x006A8C64), 26)));
    h2::vcall<uint32_t>(o, 24);
    return h2::callThis<uint32_t>(0x0042B7D0, frame);
}

} // namespace h2::impl
