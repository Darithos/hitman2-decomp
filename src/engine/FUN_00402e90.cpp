// FUN_00402e90 -- 0x00402E90 -- startup.cpp: install the debug-print handler and print two lines: stores EDX (or the default handler 0x00402EE0 when EDX is 0) into the global print
// pointer 0x006A5850 (0x00402A40 is `mov eax,[0x006A5850] ; jmp eax`: a printf-like __cdecl call through that pointer), prints the format 0x00680B34, and, when `this` is non-null, prints
// the format 0x00680B20 with the arguments ([[this]+0xC], 0x00402C90 called on [this]).
//
//   uint32_t __fastcall FUN_00402e90(void* this /*ECX*/, void* handler /*EDX*/);    // TRUE REGISTER CONVENTION: ECX and EDX are both inputs (`mov esi,ecx` ; `test edx,edx` ; `mov [0x6A5850],edx`),
//                                                                                   // no stack argument, plain RET; EAX = the result of the LAST print call (full EAX)
//
//   [0x006A5850] = handler;  if (handler == 0) [0x006A5850] = 0x00402EE0;
//   r = print(0x00680B34);                                   // __cdecl, one argument, caller cleans (`add esp,4`)
//   if (this != 0) { o = [this]; v = 0x00402C90(o);          // __thiscall, no argument, plain RET
//                    r = print(0x00680B20, [[this]+0xC], v); // __cdecl, three arguments (`add esp,0xC`); [this] is RE-READ after the call
//   }
//   return r;
// The print calls go through 0x00402A40 whose first instruction overwrites EAX, so no entry-EAX preload matters; the handler's own result is whatever EAX the callee leaves (full EAX, cdecl).
// Global 0x006A5850 is written only (declared in the lab test). Callers were not inspected (no direct caller listed by the dump); convention from the asm. Verified in the function lab
// (tests/lab/FUN_00402e90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00402e90(void* self, void* handler) {
    h2::gset<uint32_t>(0x006A5850, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(handler)));
    if (handler == nullptr) h2::gset<uint32_t>(0x006A5850, 0x00402EE0u);
    uint32_t r = h2::callCdecl<uint32_t>(0x00402A40, 0x00680B34u);
    if (self != nullptr) {
        void* const obj = h2::rdp(self, 0);
        const uint32_t v = h2::callThis<uint32_t>(0x00402C90, obj);
        void* const obj2 = h2::rdp(self, 0);                       // `mov eax,[esi]` re-read after the call
        const uint32_t f = h2::rd<uint32_t>(obj2, 0xC);
        r = h2::callCdecl<uint32_t>(0x00402A40, 0x00680B20u, f, v);
    }
    return r;
}

} // namespace h2::impl
