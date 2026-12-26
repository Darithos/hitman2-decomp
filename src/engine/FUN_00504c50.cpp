// FUN_00504c50 -- 0x00504C50 -- ZExplosive helper (called from ClassFrameUpdate at 0x005046AE and ClassCommand at 0x0050472E, `mov ecx,esi; call`): clear the dword at this+0x2E, then look the
// id stored at this+0x36 up in the engine object and, when something is found, call its virtual method 11.
//
//   uint32_t __thiscall FUN_00504c50(void* this);          // plain RET, no stack argument; EAX = 0 when the lookup finds nothing, else the result of the vf11 call (whatever that leaves)
//
//   if (&this->m2E != &stackslot) this->m2E = 0;           // push ecx ; lea eax,[ecx+0x2E] ; lea edx,[esp] ; cmp eax,edx ; jz skip   (compiler-generated "assign unless self-assignment" against the
//                                                          // address of a local: a field of `this` can never be at the address of the function's own stack slot, so the store always happens)
//   id  = *(uint32_t*)(this + 0x36);                       // read AFTER the store (the two fields do not overlap)
//   obj = 0x00424330([[0x006A8C64] + 0x98], id);           // ECX = the engine object (g_pSysInterface, pointer global, unchecked); one stack argument, RET 4 (tail jump to 0x00428470)
//   if (obj == 0) return 0;                                // `test eax,eax ; jz` : EAX = obj = 0
//   return obj->vf11();                                    // mov edx,[eax] ; mov ecx,eax ; call [edx+0x2C]: no stack argument; the receiver can be of ANY class
//
// Callee-EAX: the vf11 call goes through a naked preload thunk (ECX = obj, EAX = obj, as in the original) because the receiver's class is unknown and a slot target can return
// without writing EAX. 0x00424330 writes all of EAX (`mov ecx,[ecx+4] ; jmp 0x00428470`, whose first instruction is `mov eax,[esp+4]`), a plain call keeps its result.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/FUN_00504c50.cpp); the self-assignment guard cannot be driven (see the test). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,self ; mov eax,eaxIn ; call edx   -- a __thiscall virtual method without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_00504c50_Call0(uintptr_t /*fn*/, void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00504c50(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x2E, 0u);
    const uint32_t id = h2::rd<uint32_t>(self, 0x36);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, engine, id);
    if (obj == 0u) return 0u;
    const void* const o = reinterpret_cast<const void*>(static_cast<uintptr_t>(obj));
    const uint32_t vt = h2::rd<uint32_t>(o, 0);
    const uintptr_t fn = static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x2C));
    return FUN_00504c50_Call0(fn, const_cast<void*>(o), obj);
}

} // namespace h2::impl
