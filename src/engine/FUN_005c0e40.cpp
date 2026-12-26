// FUN_005c0e40 -- 0x005C0E40 -- dbread.cpp: read a run of typed value records from a byte stream into an array of doubles. `this` holds the stream cursor at [this+0];
// each record is a type byte (low 6 bits = type code, bit 0x40 = "another value follows", 0xFF never matches because the byte is sign-extended before the compare) plus a payload.
//
//   uint32_t __thiscall FUN_005c0e40(void* this, double* out);                    // RET 4; EAX = the number of doubles written (>= 1), all of EAX
//
//   value load (jump table 0x005C0FD8 / 0x005C1014 indexed by code-1):  1: fld double [p+1]   2: fld float [p+1]   3, 8, 10, 11: fild of the zero-extended dword [p+1]
//                                                                       else (0, 4..7, 9, 12..63): fld float [0x0063B7F0]
//   cursor advance (jump table 0x005C0FF4 / 0x005C1030):  1: p+9   2, 3, 8, 10, 11: p+5   4, 5: past the NUL-terminated string at p+1 (`repne scasb`)
//                                                         7, 9: p + dword[p+1] + 1   else (0, 6, 12..63): the cursor is not moved
//   the FIRST record is always read (whatever its 0x40 bit) into out[0]; then while the record under the cursor has bit 0x40 set, it is read into out[count++].
//   (A non-advancing code with bit 0x40 set under the cursor loops forever in the original too; the lab never builds one.)
//
// Order kept: the value is loaded from the record, the cursor [this] is written, then the double is stored (fstp). The x87 loads and the store are kept as x87 instructions
// (the brief's x87 rule: a float/double record is converted by FLD/FILD and stored by FSTP exactly like the original, NaN quieting included) in a small inline-asm helper;
// the record walk, the two jump tables (as switches) and the string scan are C++. The original's 8-aligned stack temporaries are internal (never passed to a callee).
// jump table -> switch.
// Verified in the function lab (tests/lab/FUN_005c0e40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// Load the record's value on the x87 stack like the original and store it as a double into *dst.
void FUN_005c0e40_LoadStore(uint32_t code, const uint8_t* p, double* dst) {
    uint32_t kind;
    switch (code) {
        case 1: kind = 0; break;
        case 2: kind = 1; break;
        case 3: case 8: case 10: case 11: kind = 2; break;
        default: kind = 3; break;
    }
    uint32_t q[2];
    if (kind == 0) { q[0] = h2::rd<uint32_t>(p, 1); q[1] = h2::rd<uint32_t>(p, 5); }
    else if (kind == 3) { q[0] = h2::g<uint32_t>(0x0063B7F0); q[1] = 0; }       // .rdata constant (fld float [0x0063B7F0])
    else { q[0] = h2::rd<uint32_t>(p, 1); q[1] = 0; }
    __asm {
        lea  edx, q
        mov  ecx, dst
        mov  eax, kind
        cmp  eax, 0
        jne  L_float
        fld  qword ptr [edx]
        jmp  L_store
    L_float:
        cmp  eax, 2
        je   L_int
        fld  dword ptr [edx]
        jmp  L_store
    L_int:
        fild qword ptr [edx]
    L_store:
        fstp qword ptr [ecx]
    }
}

// Advance the cursor past the record at p; returns the new cursor (p itself for the codes that do not move it).
uint8_t* FUN_005c0e40_Next(uint32_t code, uint8_t* p) {
    switch (code) {
        case 1: return p + 9;
        case 2: case 3: case 8: case 10: case 11: return p + 5;
        case 4: case 5: {
            uint32_t n = 0;
            while (p[1 + n] != 0) ++n;                                            // repne scasb from p+1
            return p + n + 2;
        }
        case 7: case 9: return p + h2::rd<int32_t>(p, 1) + 1;
        default: return p;
    }
}
} // namespace

uint32_t __fastcall FUN_005c0e40(void* self, void* /*edx*/, double* out) {
    uint8_t* p = static_cast<uint8_t*>(h2::rdp(self, 0));
    uint32_t code = p[0] & 0x3Fu;
    uint8_t* next = FUN_005c0e40_Next(code, p);
    if (next != p) h2::wr<void*>(self, 0, next);
    FUN_005c0e40_LoadStore(code, p, out);
    uint32_t count = 1;
    for (;;) {
        p = static_cast<uint8_t*>(h2::rdp(self, 0));
        const uint8_t b = p[0];
        if ((b & 0x40u) == 0) return count;                                       // (the `== 0xFF` test on the sign-extended byte never matches)
        code = b & 0x3Fu;
        next = FUN_005c0e40_Next(code, p);
        if (next != p) h2::wr<void*>(self, 0, next);
        FUN_005c0e40_LoadStore(code, p, out + count);
        ++count;
    }
}

} // namespace h2::impl
