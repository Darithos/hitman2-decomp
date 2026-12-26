// FUN_00455430 -- 0x00455430 -- zstdobj.cpp (module guess): a filter callback with a TRUE register convention: looks the object id (ECX) up with
// 0x00424320 ([g_pSysInterface+0x98], id) and, when the object exists, its flags [obj+0x3C] share a bit with the filter mask [list+0x44] and bits 10/11 (0xC00)
// of the flags are clear, appends the object pointer to the list's dword array {+0x48 base, +0x4C end, +0x50 count} if there is room.
// Census r1225 (no Ghidra function); referenced only as a function pointer: `mov dword ptr [esp+0x58],0x00455430` at 0x00456D84 (stored in a local
// callback record). ECX is read at entry (`push ecx` = the argument of 0x00424320), EDX is read at entry (`mov esi,edx`): __fastcall with both as inputs.
//
//   uint32_t __fastcall FUN_00455430(uint32_t id /*ECX*/, void* list /*EDX*/);   // plain RET, no stack argument
//
//   obj = 0x00424320([g_pSysInterface+0x98], id)   (thiscall, RET 4; jmps to 0x00428400, which writes all of EAX on every path)
//   if (!obj) return 0 ; f = obj->[0x3C] ; if (!(list[0x44] & f) || (f & 0xC00)) return obj with AL = 0 ;
//   p = list[0x48] + 4*list[0x50] ; if (p < list[0x4C]) { *p = obj ; ++list[0x50] (re-read after the store) } ; return obj with AL = 1
// EAX AT THE RET: 0 (no object), else the object pointer with its low byte replaced by 0 or 1 (`xor al,al` / `mov al,1`): all 32 bits defined.
// Verified in the function lab (tests/lab/FUN_00455430.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00455430(uint32_t ecx_in, uint32_t edx_in) {
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t obj = h2::callThis<uint32_t>(0x00424320, engine, ecx_in);
    if (obj == 0) return 0u;
    uint8_t* const list = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(edx_in));
    const uint32_t flags = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(obj)), 0x3C);
    if ((h2::rd<uint32_t>(list, 0x44) & flags) == 0) return obj & 0xFFFFFF00u;
    if (flags & 0x0C00u) return obj & 0xFFFFFF00u;
    const uint32_t base = h2::rd<uint32_t>(list, 0x48);
    const uint32_t p = base + 4u * h2::rd<uint32_t>(list, 0x50);
    if (p < h2::rd<uint32_t>(list, 0x4C)) {
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(p)), 0, obj);
        h2::wr<uint32_t>(list, 0x50, h2::rd<uint32_t>(list, 0x50) + 1u);
    }
    return (obj & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
