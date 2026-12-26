// ZTreeGroup vtable slot 171 (also ZROOM) -- 0x004558E0 -- registers the geometry object a1 in this group's child list (this->0x77, created on first use) and runs two type-dependent
// follow-ups.
//
//   uint32_t __thiscall ZTreeGroup_vf171(ZTreeGroup* this, ZGEOM* a1);    // RET 4; EAX: see below
//
//   if (*(uint32_t*)(this+0x77) == 0) {                      // UNALIGNED dword at +0x77
//       mem = cdecl 0x004DFA10(0x1C);                        // allocator (the caller pops the argument)
//       *(uint32_t*)(this+0x77) = mem ? thiscall 0x005ADE50(mem, 4, 0) : 0;     // list constructor: push 0; push 4 -> arguments (4, 0); RET 8; returns `mem`
//   }
//   list = *(uint32_t*)(this+0x77);                          // RE-READ
//   list.vf1(a1);                                            // [vtable+4], ONE stack argument (0x005ADEC0, RET 4), result dead
//   if (a1.vf187() & 0xFF) thiscall 0x00455A10(this, a1);    // [vtable+0x2EC], no arguments, AL tested; 0x00455A10: RET 4, result dead
//   r = a1.vf188();                                          // [vtable+0x2F0], no arguments, AL tested: `mov eax,[esi]; mov ecx,esi; call [eax+0x2F0]`, EAX = a1's vtable pointer at the call
//   if (r & 0xFF) r = thiscall 0x00455C00(this, a1);         // RET 4; EAX at the call = r
//   return r;
//
// EAX AT THE RET: the vf188 result when its AL is 0, otherwise 0x00455C00's result. The a1 receiver can be ANY geometry class: the vf187/vf188 targets (slots 187/188: 0x004569E0 / 0x004569F0 for
// ZROOM/ZTreeGroup, RET 0, "mov al,.." style functions flagged leaky by tools/audit_callee_eax.py) may return after writing only AL, handing back the entry EAX in bits 8..31; that
// EAX is the vtable pointer of a1 (`mov eax,[esi]`), so vf188 is called through a naked thunk that loads ECX = a1 and EAX = the vtable pointer first. vf187's result is only tested (AL) and EAX is
// overwritten by the next `mov eax,[esi]`: a plain call. 0x00455C00 and 0x00455A10 (RET 4, thiscall) write EAX on every path (audit: not leaky). The list object (vtable 0x0063B530, built by 0x005ADE50):
// slot 1 = 0x005ADEC0 (RET 4), result dead.
// NOT reproduced: the MSVC 6 SEH frame (push -1 / push 0x0062D27B / fs:[0] chain, restored before the ret): it only protects the allocation (handler frees the block when the constructor throws).
// Null path: when the allocation fails the original dereferences [this+0x77] = 0 at once; in the game 0x004DFA10 never returns null (the lab drives it with a fault-skipping vectored handler).
// Unchecked by the lab: all callees (mocked). Verified in the function lab (tests/lab/ZTreeGroup_vf171.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- virtual method without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf171_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZTreeGroup_vf171(void* self, void* /*edx*/, uint32_t a1) {
    if (h2::rd<uint32_t>(self, 0x77) == 0u) {
        const uint32_t mem = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
        uint32_t obj = 0u;
        if (mem != 0u) obj = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(mem)), 4u, 0u);
        h2::wr<uint32_t>(self, 0x77, obj);
    }
    void* const list = h2::rdp(self, 0x77);
    void* const geom = reinterpret_cast<void*>(static_cast<uintptr_t>(a1));
    h2::vcall<uint32_t>(list, 1, a1);
    if ((h2::vcall<uint32_t>(geom, 187) & 0xFFu) != 0u) h2::callThis<uint32_t>(0x00455A10, self, a1);
    const uint32_t vtp = h2::rd<uint32_t>(geom, 0);                               // mov eax,[esi]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtp)), 0x2F0);
    uint32_t r = ZTreeGroup_vf171_CallEax0(fn, a1, vtp);
    if ((r & 0xFFu) != 0u) r = h2::callThis<uint32_t>(0x00455C00, self, a1);
    return r;
}

} // namespace h2::impl
