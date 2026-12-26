// ZActor vtable slot 347 -- 0x00469AE0 (also ZTRACKLNKHM2) -- registers/updates an entry in a 4-slot table (16 bytes per slot, at this+0x4D3) keyed by (this+0x4CF, a2), after first
// clearing a matching entry of the per-index record list at this+0x4BB.
//
//   uint32_t __thiscall ZActor_vf347(ZActor* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);    // RET 16
//
//   [this+0x6C9] = 1;                                                     // byte
//   item = [this + 0x4BB + a1*4];                                         // dword array indexed by a1, unchecked
//   ebx = a3;
//   if (item && (e = 0x00463580(item, a2)) && [e] == a3 && [e+4] == a4) { // 0x00463580: thiscall RET 4 (finds the entry for a2 in item's table); 0x00463560: thiscall RET 0
//       0x00463560(e);  this->vf9();  ebx = 0;                            // vf9 = +0x24 (RET 0), result dead
//   }
//   key = [this+0x4CF];  s = 0;
//   for (i = 0; i < 4; ++i) if ([this+0x4D3+16i] == key && [this+0x4D7+16i] == a2) { s = this+0x4D3+16i; break; }
//   if (s) goto store;                                                    // EAX = a4 at `store`
//   for (j = 0; j < 4; ++j) if ([this+0x4DB+16j] == 0) { s = this+0x4D3+16j; [s] = a1; [s+4] = a2; break; }
//   if (j != 4) { [s+8] = ebx; [s+0xC] = a4; return j; }                  // Lc8: EAX = j (the loop counter, never overwritten)
//   h = [0x006A8C88];  (h ? h() : INT3);                                  // the table is FULL: assert. ESI is still 0 here (no slot was found)...
//   store: EAX = a4;  [s+8] = ebx;  [s+0xC] = a4;  return a4;             // ...so after the handler returns (or after the INT3) the original STORES THROUGH NULL: [8] = ebx, [0xC] = a4
//                                                                         // (the INT3 path has its own copy of the stores and returns EAX = 0, the tested null)
//
// EAX at the RET: a4 (an existing slot matched, or the full-table handler path), the free-slot index j (0..3), 0 (full table + null handler, after the INT3). The two full-table paths fault in the
// original (null store); they are reproduced faithfully (stores through a null pointer kept opaque with `volatile`) and the lab runs only the ORIGINAL on them (the null page cannot be mapped),
// with a vectored handler that skips the two 3-byte stores; those iterations do not compare, they only execute (they cover the handler call, the INT3 and the INT3 path's own copy of the
// stores). The handler (g_pInt3Handler, a `void(*)()`) is entered with EAX = its address, ECX = this+0x51B and EDX = the key [this+0x4CF] like the original, via a naked thunk.
// The other callees: 0x00463580 / vf9 write all of EAX on every path (statically checked; vf9's result is dead anyway), 0x00463560's result is dead.
// Not driven (untestable): the first-loop hit with `this+0x4D3+16i == 0` (a `this` pointer that wraps to 0: the original then falls into the free-slot search).
// Globals: 0x006A8C88 read once, only on the full-table path. Arity: RET 16 = a1..a4.
// Verified in the function lab (tests/lab/ZActor_vf347.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,fn ; mov ecx,ecxv ; mov edx,edxv ; call eax
__declspec(naked) void __stdcall ZActor_vf347_CallHandler(uint32_t fn, uint32_t ecxv, uint32_t edxv) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        call eax
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZActor_vf347(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    const uint32_t meA = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::wr<uint8_t>(self, 0x6C9, 1u);

    uint32_t ebx = a3;
    const uint32_t itemA = h2::rd<uint32_t>(self, static_cast<uintptr_t>(a1 * 4u + 0x4BBu));
    if (itemA != 0u) {
        const uint32_t e = h2::callThis<uint32_t>(0x00463580, reinterpret_cast<const void*>(static_cast<uintptr_t>(itemA)), a2);
        if (e != 0u) {
            const void* const ep = reinterpret_cast<const void*>(static_cast<uintptr_t>(e));
            if (h2::rd<uint32_t>(ep, 0) == a3 && h2::rd<uint32_t>(ep, 4) == a4) {
                h2::callThis<uint32_t>(0x00463560, ep);
                h2::vcall<uint32_t>(self, 9);
                ebx = 0u;
            }
        }
    }

    const uint32_t key = h2::rd<uint32_t>(self, 0x4CF);
    uint8_t* s = nullptr;
    unsigned i = 0;
    for (; i < 4u; ++i) {
        if (h2::rd<uint32_t>(me, 0x4D3u + 16u * i) == key && h2::rd<uint32_t>(me, 0x4D7u + 16u * i) == a2) {
            s = me + (i << 4) + 0x4D3u;
            break;
        }
    }
    if (s != nullptr) {                                              // `test esi,esi; jnz store`
        h2::wr<uint32_t>(s, 8, ebx);
        h2::wr<uint32_t>(s, 0xC, a4);
        return a4;
    }
    unsigned j = 0;
    for (; j < 4u; ++j) {
        if (h2::rd<uint32_t>(me, 0x4DBu + 16u * j) == 0u) {
            s = me + (j << 4) + 0x4D3u;
            h2::wr<uint32_t>(s, 0, a1);
            h2::wr<uint32_t>(s, 4, a2);
            break;
        }
    }
    if (j != 4u) {
        h2::wr<uint32_t>(s, 8, ebx);
        h2::wr<uint32_t>(s, 0xC, a4);
        return j;
    }
    // table full: the assert, then (esi == 0) the stores through null
    uint8_t* volatile nul = nullptr;
    const uint32_t fn = h2::g<uint32_t>(0x006A8C88);
    if (fn != 0u) {
        ZActor_vf347_CallHandler(fn, meA + 0x51Bu, key);
        h2::wr<uint32_t>(nul, 8, ebx);                               // faults in the game (address 8)
        h2::wr<uint32_t>(nul, 0xC, a4);
        return a4;
    }
    __debugbreak();
    h2::wr<uint32_t>(nul, 8, ebx);                                   // the INT3 path's own copy of the stores (faults the same way)
    h2::wr<uint32_t>(nul, 0xC, a4);
    return 0u;
}

} // namespace h2::impl
