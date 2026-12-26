// ZItemTemplate vtable slot 170 -- 0x00472CF0 -- look up (or create) the entity of this template's class in `loader` and initialise it with a reference to this template.
//
//   uint32_t __thiscall ZItemTemplate_vf170(ZItemTemplate* this, ZLoader* loader);          // RET 4; EAX = the created/found object (0 when the loader returns none)
//
// t   = this->vf171();                                                         // vtable +0x2AC, no stack arg; EAX at the call = this' vtable pointer
// rec = 0x00422C00([g_pSysInterface]->0x98 /*ECX*/, t, 0);                     // __thiscall-like RET 8 (the callee ignores ECX), result record dereferenced UNCHECKED: rec->0x23
// name = this->4;  if (name == 0) name = 0x00684A94;                           // address of a global (a default string)
// obj = loader->vf159(name, 0x4954454D /*'METI'*/, rec->0x23, 0, 1);           // vtable +0x27C, 5 stack args (RET 20); EAX at the call = name
// if (obj != 0) {
//     vt = obj->0;                                                             // EBX: the vtable pointer is read BEFORE the next call and used for the call after it
//     ref = 0x00424310([g_pSysInterface]->0x98 /*global re-read*/, this);      // GeomPtrToRef, __thiscall, 1 stack arg (full EAX on every path)
//     vt[0x2C0/4](obj, ref);                                                   // vf176, 1 stack arg
//     obj->vf82();                                                             // vtable +0x148, no stack arg
//     0x005BBFA0(obj->8 /*ECX*/, 0x800000, 0);                                 // __thiscall, 2 stack args (RET 8), result ignored
//     obj->vf67(1, 0, 0, 0);  obj->vf83();  obj->vf67(2, 0, 0, 0);             // vtable +0x10C (4 args, RET 16), +0x14C (no args)
// }
// return obj;                                                                  // `mov eax,esi`
//
// Callee-EAX: obj is the result of vf159 of an unknown class (`loader` may be any class): the call goes through a naked thunk that preloads ECX and EAX like the original (EAX = name); a callee
// that returns without writing EAX hands back that value (then it is dereferenced, as in the original). vf171's result (passed to 0x00422C00) is preloaded with EAX = this' vtable pointer
// likewise. 0x00424310 writes the full EAX on every path; 0x00422C00 returns EAX = 0 or the record (xor eax,eax / mov eax,esi) and its result is only dereferenced here.
// Global read: 0x006A8C64 (pointer, twice). Address-of: 0x00684A94. Verified in the function lab (tests/lab/ZItemTemplate_vf170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method WITHOUT stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ItemTemplateVf170_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push 5 arguments ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method with FIVE stack arguments (RET 20) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ItemTemplateVf170_Call5(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    __asm {
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        mov  edx, [esp + 24]
        mov  ecx, [esp + 28]
        mov  eax, [esp + 32]
        call edx
        ret  32
    }
}
uint32_t slotFn(const void* obj, unsigned slot) {
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4);
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
const void* bitsPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZItemTemplate_vf170(void* self, void* /*edx*/, void* loader) {
    const uint32_t me = ptrBits(self);
    const uint32_t t = ItemTemplateVf170_Call0(slotFn(self, 171), me, h2::rd<uint32_t>(self, 0));
    void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t rec = h2::callThis<uint32_t>(0x00422C00, helper, t, 0u);
    const uint32_t recField = h2::rd<uint32_t>(bitsPtr(rec), 0x23);
    uint32_t name = h2::rd<uint32_t>(self, 4);
    if (name == 0) name = ptrBits(h2::gaddr(0x00684A94));
    const uint32_t obj = ItemTemplateVf170_Call5(slotFn(loader, 159), ptrBits(loader), name, name, 0x4954454Du, recField, 0u, 1u);
    if (obj != 0) {
        const void* const o = bitsPtr(obj);
        const uint32_t vt = h2::rd<uint32_t>(o, 0);
        const uint32_t ref = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), me);
        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t)>(h2::rd<uint32_t>(bitsPtr(vt), 0x2C0))(o, ref);
        h2::vcall<uint32_t>(o, 82);
        h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(o, 8), 0x800000u, 0u);
        h2::vcall<uint32_t>(o, 67, 1u, 0u, 0u, 0u);
        h2::vcall<uint32_t>(o, 83);
        h2::vcall<uint32_t>(o, 67, 2u, 0u, 0u, 0u);
    }
    return obj;
}

} // namespace h2::impl
