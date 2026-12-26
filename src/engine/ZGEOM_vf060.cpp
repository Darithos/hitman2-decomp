// ZGEOM vtable slot 60 -- 0x0043D440 -- create / look up a child object for a1 (0x00422810), register this with it and with the child list this+0x10->8, and report it through vf65.
//
//   uint32_t __thiscall ZGEOM_vf060(void* this, uint32_t a1, uint32_t a2);        // RET 8; EAX = 0 (nothing created) or the object 0x00422810 returned
//
// eng = [[0x006A8C64] + 0x98];                                           // g_pSysInterface: global POINTER, used unchecked
// obj = callThis(0x00422810, eng, a1, this, 0);                          // __thiscall, 3 stack arguments (RET 12: pushed 0, this, a1); the result is kept in ESI
// if (!obj) return 0;                                                    // EAX = 0 (the zero result)
// obj->vf31(this);                                                       // vtable +0x7C, 1 argument, result dead
// this.vf17();                                                           // vtable +0x44, no argument, result dead
// blk = [this+0x10];
// if (![blk+8]) {                                                        // lazily create the child list at [this+0x10]+8
//     p = callCdecl(0x004DFA10, 0x1C);  list = p ? callThis(0x005ADE50, p, 2, 0) : 0;  [[this+0x10]+8] = list;     // [this+0x10] is read AGAIN for the store
// }
// g = [0x006A8C58];                                                      // allocator-like global object (pointer global)
// if (g->vf7(obj)) arg = 0;                                              // vtable +0x1C, 1 argument; the original calls it with EAX = the vtable pointer ([ecx])
// else {
//     g = [0x006A8C58];                                                  // global read again
//     fn = [g+8];
//     if (fn && !(g->0x0C >u obj) && obj <u g->0x10) arg = fn(ecx = obj);    // COMPUTED CALL `mov ecx,esi; call eax` (EAX = fn at the call; result = arg)
//     else { arg = [obj-4]; if (!arg) g->vf41(obj);  arg = [obj-4]; }        // vtable +0xA4 of g (ECX = g still), result dead
// }
// [[this+0x10]+8]->vf1(arg);                                             // vtable +4 of the list object, 1 argument, result dead
// this.vf65(obj, a2);                                                    // vtable +0x104 of this, 2 arguments (pushed a2, obj), result dead
// return obj;                                                            // mov eax,esi
//
// EAX AT THE RET: `mov eax,esi` = the 0x00422810 result (a full write), or 0 on the early exit (ESI = 0). The two calls whose result is USED (vf7's zero/non-zero test and the function
// pointer's result that becomes the vf1 argument) have unknown callees (allocator-like global object of unknown class; a function pointer stored in it): both go through naked helpers that
// load ECX and the EAX the original has at the call (vf7: the vtable pointer; the function pointer: the pointer itself), so a callee that returns without writing all of EAX is handled.
// 0x00422810 is non-leaky (RET 12, writes EAX on every path). The vf31 / vf17 / vf41 / vf1 / vf65 results are dead.
// The original builds an MSVC 6 exception frame (fs:[0]) around the allocation + constructor; it is NOT reproduced. A null allocation result: the original stores 0 into [[this+0x10]+8] and
// dereferences it later (crash in the game too); the same here (the lab compares the log and the stores up to the fault).
// Not checked by the lab: the real callees and the function pointer (mocked); EDX at the vf7 entry; the stack depth of the computed call.
// Verified in the function lab (tests/lab/ZGEOM_vf060.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGEOM_vf060_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// mov ecx, ecxv ; mov eax, fn ; call eax   -- `call eax` with ECX = ecxv and EAX = the function pointer itself (no stack argument)
__declspec(naked) uint32_t __stdcall ZGEOM_vf060_CallPtr(uint32_t fn, uint32_t ecxv) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        call eax
        ret  8
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* fromBits(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
uintptr_t slotFn(uint32_t vt, unsigned byteOff) { return h2::rd<uint32_t>(fromBits(vt), byteOff); }
} // namespace

uint32_t __fastcall ZGEOM_vf060(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00422810, eng, a1, ptrBits(self), 0u);
    if (obj == 0u) return 0u;
    void* const objp = fromBits(obj);
    h2::vcall<uint32_t>(objp, 31, ptrBits(self));
    h2::vcall<uint32_t>(self, 17);
    if (h2::rd<uint32_t>(h2::rdp(self, 0x10), 8) == 0u) {
        void* const p = h2::callCdecl<void*>(0x004DFA10, 0x1Cu);
        void* const list = p ? h2::callThis<void*>(0x005ADE50, p, 2u, 0u) : nullptr;
        h2::wr<uint32_t>(h2::rdp(self, 0x10), 8, ptrBits(list));
    }
    void* g = h2::gp(0x006A8C58);
    const uint32_t vt = h2::rd<uint32_t>(g, 0);
    uint32_t arg;
    if (ZGEOM_vf060_CallEax1(slotFn(vt, 0x1C), ptrBits(g), vt, obj) != 0u) {
        arg = 0u;
    } else {
        g = h2::gp(0x006A8C58);
        const uint32_t fn = h2::rd<uint32_t>(g, 8);
        if (fn != 0u && !(h2::rd<uint32_t>(g, 0x0C) > obj) && obj < h2::rd<uint32_t>(g, 0x10)) {
            arg = ZGEOM_vf060_CallPtr(fn, obj);
        } else {
            arg = h2::rd<uint32_t>(static_cast<const uint8_t*>(objp) - 4, 0);
            if (arg == 0u) h2::vcall<uint32_t>(g, 41, obj);
            arg = h2::rd<uint32_t>(static_cast<const uint8_t*>(objp) - 4, 0);
        }
    }
    h2::vcall<uint32_t>(h2::rdp(h2::rdp(self, 0x10), 8), 1, arg);
    h2::vcall<uint32_t>(self, 65, obj, a2);
    return obj;
}

} // namespace h2::impl
