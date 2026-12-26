// FUN_00424700 -- 0x00424700 -- register the destructor of the global object at 0x006A8330 for program exit: `push 0x424710 ; call 0x005A1CFE (atexit) ; pop ecx ; ret`.
//
//   uint32_t __thiscall FUN_00424700(void);      // plain RET, no stack argument (single caller: the CRT static-initializer chain, `call 0x00424700` at 0x004246E5); ECX is not read
//
//   return 0x005A1CFE(0x00424710);               // __cdecl atexit, one argument (`push 0x424710 ; call ; ... pop ecx`: the caller cleans); EAX = its result: `neg eax ; sbb eax,eax ; pop ecx ;
//                                                //   neg eax ; dec eax ; ret` writes the FULL EAX, so a plain call returns exactly what the original leaves
//
// 0x00424710 is the address of the compiler-generated exit thunk (`mov ecx,0x6A8330 ; jmp 0x00424730`): the callee only stores it, it is passed as a plain number.
// Verified in the function lab (tests/lab/FUN_00424700.cpp; atexit is mocked). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00424700(void* /*ecx*/, void* /*edx*/) {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00424710u);
}

} // namespace h2::impl
