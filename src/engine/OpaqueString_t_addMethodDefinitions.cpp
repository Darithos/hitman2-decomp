// OpaqueString_t::addMethodDefinitions(OpaqueMethodList_t&) -- 0x005E0740 (opaquetype_string.cpp) -- declares the 11 script methods of the String
// opaque type (toUpper, startsWith, endsWith, contains, the assignment / concat / compare operators; names from the PS2 twin) in the method list with
// OpaqueMethodList_t::addMethod 0x005DF170 (name, result type, argument types: addresses of .data strings), and after each one registers its
// implementation with registerCallMethod 0x005E0700 when the byte list->0x0C is set (re-read after every addMethod). Finally it clears list->0x0C and
// hands the list to the base addMethodDefinitions 0x005DE720.
//
//   uint32_t __thiscall OpaqueString_t_addMethodDefinitions(OpaqueString_t* this, OpaqueMethodList_t* list);   // RET 4
//
// EAX at return: the result of the last call, 0x005DE720 (__thiscall, RET 4, ECX = this). That callee always writes all of EAX: its own callees
// 0x005DF170 (ends in `mov eax,[esp+0x14]` / `mov eax,[esi+4]` paths before RET 0xC) and 0x005DE6E0 write EAX, and it does `mov al,[esi+0xc]` itself.
// Callees: 0x005DF170 = __thiscall on the LIST (RET 0xC, 3 args), 0x005E0700 = registerCallMethod (RET 4, does not read ECX; the original passes
// ECX = this), 0x005DE720 = __thiscall on this (RET 4).
// Verified in the function lab (tests/lab/OpaqueString_t_addMethodDefinitions.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall OpaqueString_t_addMethodDefinitions(void* self, void* /*edx*/, void* list) {
    struct Def { uint32_t name, result, args, method; };
    static const Def kDefs[11] = {
        {0x0069C74Cu, 0x0069C754u, 0x006A537Cu, 0x005DFD20u},
        {0x0069C738u, 0x0069C744u, 0x0069C754u, 0x005DFF00u},
        {0x0069C72Cu, 0x0069C744u, 0x0069C754u, 0x005E0090u},
        {0x0069C720u, 0x0069C744u, 0x0069C754u, 0x005DFE00u},
        {0x0069C718u, 0x006A537Cu, 0x006A537Cu, 0x005E0200u},
        {0x0069C710u, 0x006A537Cu, 0x006A537Cu, 0x005E0330u},
        {0x0069C708u, 0x006A537Cu, 0x006A537Cu, 0x005E03E0u},
        {0x0069C46Cu, 0x006A537Cu, 0x006A537Cu, 0x005DFA80u},
        {0x0069C704u, 0x006A537Cu, 0x006A537Cu, 0x005DF880u},
        {0x0069C700u, 0x006A537Cu, 0x006A537Cu, 0x005DF880u},
        {0x0069C6F8u, 0x006A537Cu, 0x006A537Cu, 0x005DFA80u},
    };
    for (const Def& d : kDefs) {
        h2::callThis<uint32_t>(0x005DF170, list, h2::gaddr(d.name), h2::gaddr(d.result), h2::gaddr(d.args));   // list->addMethod(...)
        if (h2::rd<uint8_t>(list, 0x0C) != 0) h2::callThis<uint32_t>(0x005E0700, self, d.method);            // registerCallMethod(fn)
    }
    h2::wr<uint8_t>(list, 0x0C, 0);
    return h2::callThis<uint32_t>(0x005DE720, self, list);                                                     // base addMethodDefinitions
}

} // namespace h2::impl
