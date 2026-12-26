// CMapIconDraw_create -- 0x00542760 -- static factory: allocate 0x820 bytes (default allocator 0x0043EE00, or the tagged allocator 0x0043EE60 when the tag argument is non-zero), run the base
// constructor 0x00455100 (ZSTDOBJ ctor), set the vtable and register the new object with the scene com object.
//
//   uint32_t __fastcall CMapIconDraw_create(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2);     // RET 8; the original reads ECX and EDX at entry (forwarded to the base constructor)
//   (Ghidra: void __fastcall; MSVC 6 factory with two register arguments and two stack arguments)
//
// p = a2 ? cdecl 0x0043EE60(0x820, a2) : cdecl 0x0043EE00(0x820);   if (!p) return 0;
// callThis(0x00455100, p, a1, ecx, edx);                                  // base ctor, RET 12, result ignored
// [p+0x18] = 0;  [p] = 0x0065B258;                                        // (in this order, after the base constructor)
// E1 = [g_pSysInterface 0x006A8C64] -> +0x98;  com = callThis(0x00422270, E1);        // GetSceneCom = E1 + 0x1C4B, RET 0
// E2 = [0x006A8C64] -> +0x98 (the global and the field are RE-READ);  vt = [com];       // vtable read BEFORE the next call
// ref = callThis(0x00424310, E2, p);                                       // GeomPtrToRef(p), 1 stack arg (tail jmp to 0x004283E0, RET 4)
// com.vf24(0x00691C80 /*address of a global*/, ref, 0x10)   -- slot +0x60, __thiscall, THREE stack args (RET 12): the `push 0x10` before the 0x00424310 call belongs to this call
// return p;
// EAX AT THE RET: `mov eax,esi` after the virtual call -- the new object (the vcall result is dead); 0 when the allocation failed.
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read twice, used unchecked); 0x00691C80 is passed by ADDRESS (h2::gaddr). The MSVC 6 exception frame is not reproduced (not observable).
// Verified in the function lab (tests/lab/CMapIconDraw_create.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall CMapIconDraw_create(uint32_t ecx, uint32_t edx, uint32_t a1, uint32_t a2) {
    uint32_t p;
    if (a2 != 0u) {
        p = h2::callCdecl<uint32_t>(0x0043EE60, 0x820u, a2);
    } else {
        p = h2::callCdecl<uint32_t>(0x0043EE00, 0x820u);
    }
    if (p == 0u) return 0u;
    void* const obj = P(p);
    h2::callThis<uint32_t>(0x00455100, obj, a1, ecx, edx);
    wr<uint32_t>(obj, 0x18, 0u);
    wr<uint32_t>(obj, 0x00, 0x0065B258u);
    void* const e1 = rdp(h2::gp(0x006A8C64), 0x98);
    void* const com = P(h2::callThis<uint32_t>(0x00422270, e1));
    void* const e2 = rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vt = rd<uint32_t>(com, 0);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, e2, p);
    typedef uint32_t(__thiscall * Slot24)(const void*, uint32_t, uint32_t, uint32_t);
    const uint32_t fn = rd<uint32_t>(P(vt), 0x60);
    reinterpret_cast<Slot24>(static_cast<uintptr_t>(fn))(com, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00691C80))), ref, 0x10u);
    return p;
}

} // namespace h2::impl
