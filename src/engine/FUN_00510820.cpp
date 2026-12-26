// FUN_00510820 -- 0x00510820 -- return the ADDRESS of the global at 0x0068EA38: `mov eax,0x0068EA38 ; ret`.
//
//   uint32_t __cdecl FUN_00510820(void);     // plain RET, no stack argument, ECX/EDX not read (callers 0x0053167C in FUN_005315A0 and 0x0056FA7D in MapActionStrings: `call 0x00510820`,
//                                            // then the result is stored / used as a pointer; nothing pushed, nothing popped afterwards)
//
// EAX AT THE RET: the full 32-bit constant 0x0068EA38 (a `mov eax,imm32`). The global itself is never read or written, so there is nothing to declare in the Scene.
// Verified in the function lab (tests/lab/FUN_00510820.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_00510820() {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068EA38)));
}

} // namespace h2::impl
