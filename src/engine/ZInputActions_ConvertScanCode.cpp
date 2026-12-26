// ZInputActions::ConvertScanCode(code) -- 0x00408430 (ZInputActions vtable 0x0063B758, slot 32 at 0x0063B7D8) -- map a keyboard scan code through the (value, key) table at 0x00682140.
//
//   uint32_t __thiscall ZInputActions_ConvertScanCode(ZInputActions* this /* ECX is never read */, uint32_t code);   // RET 4; EAX = the converted code, or `code`
//
// if (g_pSysInterface->noConvert /* byte [+0x63] */) return code;
// key = table[0].key;                             // dword [0x00682144]
// if (key > (int32_t)code) return code;           // signed compare (jg): the first key is the smallest, the table is sorted ascending
// if (key == 0) return code;                      // empty table
// for (i = 0;;) { if (key == code) return table[i].value;  key = table[++i].key  /* mov ecx,[i*8+0x68214C] (OLD i) ; inc */;  if (key == 0) return code; }
//
// The table is 8-byte entries {value @ 0x00682140 + 8*i, key @ 0x00682144 + 8*i} ending with a zero key. The image holds it initialised (first entry value 0x011C, key 0x9C ...).
// Globals (declared in the test): 0x006A8C64 (pointer, byte [+0x63] read), 0x00682140 (table values, indexed), 0x00682144 (first key), 0x0068214C (the following keys, indexed).
// EAX is written in full on every path (`code`, or the value loaded from the table).
// Decided from the asm: __thiscall-shaped, one stack argument, `RET 4`, ECX is only ever written (`mov cl,[eax+0x63]`, `mov ecx,[0x682144]`): `this` is ignored. Only the vtable references it.
// Verified in the function lab (tests/lab/ZInputActions_ConvertScanCode.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;

uint32_t __fastcall ZInputActions_ConvertScanCode(void* /*self*/, void* /*edx*/, uint32_t code) {
    const void* const sys = h2::gp(0x006A8C64);
    if (rd<uint8_t>(sys, 0x63) != 0) return code;
    int32_t key = h2::g<int32_t>(0x00682144);
    if (key > static_cast<int32_t>(code)) return code;
    if (key == 0) return code;
    uint32_t i = 0;
    for (;;) {
        if (static_cast<uint32_t>(key) == code) return h2::g<uint32_t>(0x00682140 + 8u * i);
        key = h2::g<int32_t>(0x0068214C + 8u * i);
        ++i;
        if (key == 0) return code;
    }
}

} // namespace h2::impl
