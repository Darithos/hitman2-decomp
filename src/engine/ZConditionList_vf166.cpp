// ZConditionList vtable slot 166 -- 0x0046F030 -- float-valued function of a record: computes a value from the record, the object's position and slots 167/168; the result is also stored into rec->+0x10.
//
//   float __thiscall ZConditionList_vf166(ZConditionList* this, uint32_t id, float* pos, ZGEOM* obj, Rec* rec);   // RET 0x10, result in ST0 (declared double below, see RESULT)
//
// `rec` (the last argument) is a record with: +0x00 raw float bits (a squared distance / strength), +0x0C float weight, +0x10 float OUTPUT (this function writes it, exactly once, on every path),
// +0x1C dword id filter. `pos` is a 3-float vector, `obj` a game object whose vtable slot 34 (+0x88) fills a 3-float position.
//
//   zero = float at 0x0063B7F0 (0.0),  limit = float at 0x00640848 (200.0)
//   if (rec.id != 0 && rec.id != id)        -> done(zero)          (the compare is on the dwords)
//   if (rec.f0C == zero)                    -> done(zero)          (ordered equal only: a NaN weight carries on)
//   d  = sqrt(rec.raw0)                     0x00412F90, __stdcall RET 4, `fld [esp+4] ; fsqrt` (the argument is pushed as raw bits)
//   x1 = this.vf167(d, 0, 0, 2000.0f)       slot 167 = 0x0046CA80, float in ST0, RET 0x10 (the four arguments are raw dwords: d's bits, 0, 0, 0x44FA0000)
//   r2 = this.vf168(pos, obj)               slot 168 = 0x0046EE60, float in ST0, RET 8
//   pe = (r2 * rec.f0C) * x1                x87, NOT rounded; pf = (float)pe is what is kept in memory (FST m32); rec.f0C is read AFTER both calls
//   if (d > limit)                          -> rec.f10 = pf; return pe          (the unrounded product is left in ST0)
//   if (pe == zero)                         -> done(zero)
//   v[3] = {0,0,0}; obj.vf34(v);            slot 34 = 0x0043D0C0 (RET 4); v is the 12 bytes of the original's frame between its locals and the return address
//   dist = 0x005C1E00(pos in ECX, v in EDX) __fastcall-style, RET 0: float distance in ST0 (it leaves a stack address in EAX, which nobody reads)
//   if (d + limit > dist) -> done(pf)  else -> done(zero)       (ordered: a NaN dist gives zero)
//   done(x): rec.f10 = (float)x; return x.
//
// RESULT / EAX: the result is the x87 value in ST0, like ZGEOM_vf098 / ZConditionList_vf167. It is declared `double` so the return keeps the unrounded product `pe` (the path `d > limit`
// returns ST0 = the extended-precision product of the original; with the game's 24-bit precision control that is the same number as this double, it only differs at 64-bit control
// beyond the 53rd bit). Every other path returns a float value. EAX at the RET is NOT part of the result of a float function: in the original it is the x87 status word
// (FNSTSW AX, upper half = leftovers such as rec.id or a callee's stack-address EAX); it is neither reproduced nor compared (no caller of a float method can use it).
// Verified in the function lab (tests/lab/ZConditionList_vf166.cpp, at FNLAB_PC=24 and 53 bit for bit, at 64 within a double ulp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// FLD / FST m32 of a result that is the float `v`: store it into rec->+0x10 and hand it back in ST0.
inline double ZConditionList_vf166_Done(void* rec, float v) {
    wr<float>(rec, 0x10, v);
    return v;
}
} // namespace

double __fastcall ZConditionList_vf166(void* self, void* /*edx*/, uint32_t id, void* pos, void* obj, void* rec) {
    const void* const kZero = reinterpret_cast<const void*>(0x0063B7F0);
    const void* const kLimit = reinterpret_cast<const void*>(0x00640848);
    const float zero = rd<float>(kZero, 0);
    const uint32_t filter = rd<uint32_t>(rec, 0x1C);
    if (filter != 0 && filter != id) return ZConditionList_vf166_Done(rec, zero);
    if (rd<float>(rec, 0x0C) == rd<float>(kZero, 0)) return ZConditionList_vf166_Done(rec, zero);

    const float d = h2::callStd<float>(0x00412F90, rd<uint32_t>(rec, 0x00));
    uint32_t dBits;
    std::memcpy(&dBits, &d, 4);
    const float x1 = h2::vcall<float>(self, 167, dBits, 0u, 0u, 0x44FA0000u);
    const double r2 = h2::vcall<double>(self, 168, pos, obj);
    const double pe = (r2 * rd<float>(rec, 0x0C)) * x1;
    const float pf = static_cast<float>(pe);

    if (d > rd<float>(kLimit, 0)) {
        wr<float>(rec, 0x10, pf);
        return pe;
    }
    if (pe == rd<float>(kZero, 0)) return ZConditionList_vf166_Done(rec, zero);

    uint32_t frame[4] = {0, 0, 0, 0};                 // the original's 16-byte local area: [0] holds `zero`, [1..3] is the vector the vf34 call fills (up to the return address)
    std::memcpy(&frame[0], &zero, 4);
    uint32_t* const v = &frame[1];
    h2::vcall<uint32_t>(obj, 34, v);
    typedef double(__fastcall * DistFn)(const void* ecx, const void* edx);
    const double dist = reinterpret_cast<DistFn>(h2::resolveCall(0x005C1E00))(pos, v);
    if (static_cast<double>(d) + rd<float>(kLimit, 0) > dist) return ZConditionList_vf166_Done(rec, pf);
    return ZConditionList_vf166_Done(rec, zero);
}

} // namespace h2::impl
