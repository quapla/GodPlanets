// Part of GodPlanets. First version translated from compatibility/pascal/fpcreal.pas (VPA64 4.1.85); this file is the source now.
#include "fpcreal.h"
namespace GodPlanet {
namespace ufpcreal {
struct TFloatFormatProfile;
struct TDIY_FP;
struct TDIY_FP_Power_of_10;
struct TSplitFloat;
struct TSplitFloat_1;
enum TReal_Type : i32 { RT_S32REAL, RT_S64REAL, RT_S80REAL, RT_SC80REAL, RT_C64BIT, RT_CURRENCY, RT_S128REAL };
struct TFloatFormatProfile {
  i16 nDig_mantissa, nDig_exp10;
};
static_assert(sizeof(TFloatFormatProfile)==4);
struct TDIY_FP {
  u64 f;
  i16 e;
};
static_assert(sizeof(TDIY_FP)==16);
struct TDIY_FP_Power_of_10 {
  ufpcreal::TDIY_FP c_;
  i16 e10;
};
static_assert(sizeof(TDIY_FP_Power_of_10)==24);
using TAsciiDigits = rt::Arr<u8,0,39>;
#pragma pack(push,1)
struct TSplitFloat {
  union {
    struct {
      double f;
    };
    struct {
      rt::Arr<u8,0,7> b;
    };
    struct {
      rt::Arr<u16,0,3> w;
    };
    struct {
      rt::Arr<u32,0,1> d;
    };
    struct {
      u64 l;
    };
  };
};
#pragma pack(pop)
static_assert(sizeof(TSplitFloat)==8);
#pragma pack(push,1)
struct TSplitFloat_1 {
  union {
    struct {
      double f;
    };
    struct {
      rt::Arr<u8,0,7> b;
    };
    struct {
      rt::Arr<u16,0,3> w;
    };
    struct {
      rt::Arr<u32,0,1> d;
    };
    struct {
      u64 l;
    };
  };
};
#pragma pack(pop)
static_assert(sizeof(TSplitFloat_1)==8);
u32 BSRdword(u32 x);
u32 BSRqword(u64 x);
ufpcreal::TDIY_FP diy_fp_multiply(const ufpcreal::TDIY_FP& x, const ufpcreal::TDIY_FP& y, Bool normalize);
void diy_fp_cached_power10(i16 exp10, ufpcreal::TDIY_FP_Power_of_10& factor);
void str_real(i16 min_width, i16 frac_digits, double v_, ufpcreal::TReal_Type real_type, rt::PStr<255>& str);
void str_real_iso(i32 len, i32 f, double d, ufpcreal::TReal_Type real_type, rt::PStr<255>& s);
double val_real(const rt::PStr<255>& src, i64& err_pos);
#pragma pack(push,1)
struct PC {
  rt::Arr<ufpcreal::TFloatFormatProfile,0,6> float_format = {{{.nDig_mantissa = 10, .nDig_exp10 = 2}, {.nDig_mantissa = 17, .nDig_exp10 = 3}, {.nDig_mantissa = 21, .nDig_exp10 = 4}, 
        {.nDig_mantissa = 21, .nDig_exp10 = 4}, {.nDig_mantissa = 19, .nDig_exp10 = 4}, {.nDig_mantissa = 19, .nDig_exp10 = 2}, 
        {.nDig_mantissa = 36, .nDig_exp10 = 4}}};
  rt::PStr<3> C_STR_INF = rt::PStr<3>(rt::lit("Inf"));
  rt::PStr<3> C_STR_QNAN = rt::PStr<3>(rt::lit("Nan"));
  rt::Arr<ufpcreal::TDIY_FP_Power_of_10,0,9> diy_fp_cached_power10_base = {{{.c_ = {.f = 9394170331095332912ULL, .e = -362}, .e10 = -90}, {.c_ = {.f = 16296287810675888690ULL, .e = -303}, .e10 = -72}, 
        {.c_ = {.f = 14134776518227074637ULL, .e = -243}, .e10 = -54}, {.c_ = {.f = 12259964326927110867ULL, .e = -183}, .e10 = -36}, 
        {.c_ = {.f = 10633823966279326983ULL, .e = -123}, .e10 = -18}, {.c_ = {.f = 9223372036854775808ULL, .e = -63}, .e10 = 0}, 
        {.c_ = {.f = 16000000000000000000ULL, .e = -4}, .e10 = 18}, {.c_ = {.f = 13877787807814456755ULL, .e = 56}, .e10 = 36}, 
        {.c_ = {.f = 12037062152420224082ULL, .e = 116}, .e10 = 54}, {.c_ = {.f = 10440487148797639243ULL, .e = 176}, .e10 = 72}}};
  rt::Arr<ufpcreal::TDIY_FP_Power_of_10,0,1> diy_fp_cached_power10_factor_plus = {{{.c_ = {.f = 17782069995880619868ULL, .e = 534}, .e10 = 180}, {.c_ = {.f = 17141345490289066628ULL, .e = 1132}, .e10 = 360}}};
  rt::Arr<ufpcreal::TDIY_FP_Power_of_10,0,1> diy_fp_cached_power10_factor_minus = {{{.c_ = {.f = 9568131466127621947ULL, .e = -661}, .e10 = -180}, {.c_ = {.f = 9925777620949172098ULL, .e = -1259}, .e10 = -360}}};
  rt::Arr<i8,0,49> diy_fp_cached_power10_corrector = {{0, 0, 0, 0, 1, 0, 0, 0, 1, -1, 0, 1, 1, 1, -1, 0, 0, 1, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, -1, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, 1, 0, 0, 0, 
        -1, 0}};
  rt::Arr<u32,0,9> gen_digits_32_digits = {{0, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000}};
  double k_comp_D_LOG10_2 = 0.3010299956639812;
  rt::Arr<ufpcreal::TDIY_FP_Power_of_10,0,17> factor_10_inexact_factor = {{{.c_ = {.f = 9223372036854775808ULL, .e = -63}, .e10 = 0}, {.c_ = {.f = 14757395258967641293ULL, .e = -67}, .e10 = -1}, 
        {.c_ = {.f = 11805916207174113034ULL, .e = -70}, .e10 = -2}, {.c_ = {.f = 9444732965739290427ULL, .e = -73}, .e10 = -3}, 
        {.c_ = {.f = 15111572745182864684ULL, .e = -77}, .e10 = -4}, {.c_ = {.f = 12089258196146291747ULL, .e = -80}, .e10 = -5}, 
        {.c_ = {.f = 9671406556917033398ULL, .e = -83}, .e10 = -6}, {.c_ = {.f = 15474250491067253436ULL, .e = -87}, .e10 = -7}, 
        {.c_ = {.f = 12379400392853802749ULL, .e = -90}, .e10 = -8}, {.c_ = {.f = 9903520314283042199ULL, .e = -93}, .e10 = -9}, 
        {.c_ = {.f = 15845632502852867519ULL, .e = -97}, .e10 = -10}, {.c_ = {.f = 12676506002282294015ULL, .e = -100}, .e10 = -11}, 
        {.c_ = {.f = 10141204801825835212ULL, .e = -103}, .e10 = -12}, {.c_ = {.f = 16225927682921336339ULL, .e = -107}, .e10 = -13}, 
        {.c_ = {.f = 12980742146337069071ULL, .e = -110}, .e10 = -14}, {.c_ = {.f = 10384593717069655257ULL, .e = -113}, .e10 = -15}, 
        {.c_ = {.f = 16615349947311448411ULL, .e = -117}, .e10 = -16}, {.c_ = {.f = 13292279957849158729ULL, .e = -120}, .e10 = -17}}};
};
#pragma pack(pop)
static PC pc;

u32 BSRdword(u32 x) {
  u32 n;
  u32 BSRdword_r;
  n = 0;
  while ((i64)x > 1) {
    x = rt::shru(x, 1);
    ++n;
  }
  BSRdword_r = n;
  return BSRdword_r;
}

u32 BSRqword(u64 x) {
  u32 n;
  u32 BSRqword_r;
  n = 0;
  while (x > 1) {
    x = rt::shr64(x, 1);
    ++n;
  }
  BSRqword_r = n;
  return BSRqword_r;
}

// ***************************************************************************
// * diy_fp_multiply
// *
// * "Do-It-Yourself Floating Point" multiplication routine
// *
// * Simplified implementation:
// *  > restricted input:
// *     - both operands should be normalized
// *  > relaxed output:
// *     - rounding is simple [half is rounded-up]
// *     - normalization is optional and performed at the very end if requested
// *       [at most 1 shift required since both multipliers are normalized]
// *
// * Used by:
// *   [all] float<->ASCII
// *   [>32] diy_fp_cached_power10
// *
// ***************************************************************************
struct diy_fp_multiply_F {
  const ufpcreal::TDIY_FP& x;
  const ufpcreal::TDIY_FP& y;
  Bool normalize;
  u32 a;
  u32 b;
  u32 c_;
  u32 d;
  u64 ac;
  u64 bc;
  u64 ad;
  u64 bd;
  u64 t1;
  ufpcreal::TDIY_FP diy_fp_multiply_r;
  static constexpr i64 C_1_SHL_31 = 2147483648LL;
  // -------------------------------------------------------
  // | u32_mul_u32_to_u64 [local]
  // |
  // | Local routine of the "diy_fp_multiply"; common to float64..float128:
  // |     uint32 * uint32 -> uint64
  // |
  // *-------------------------------------------------------
  u64 u32_mul_u32_to_u64(u32 a, u32 b) {
    u64 u32_mul_u32_to_u64_r;
    // it seems this pattern is very tightly optimized by FPC at least for i386
    u32_mul_u32_to_u64_r = (u64)a * (i64)b;
    return u32_mul_u32_to_u64_r;
  }
  ufpcreal::TDIY_FP run() {
    a = (u32)(x.f >> 32);
    b = x.f;
    c_ = (u32)(y.f >> 32);
    d = y.f;
    ac = u32_mul_u32_to_u64(a, c_);
    bc = u32_mul_u32_to_u64(b, c_);
    ad = u32_mul_u32_to_u64(a, d);
    bd = u32_mul_u32_to_u64(b, d);
    t1 = 2147483648LL + (i64)(u32)(bd >> 32) + (i64)(u32)(bc) + (i64)(u32)(ad);
    diy_fp_multiply_r.f = ac + (i64)(u32)(ad >> 32) + (i64)(u32)(bc >> 32) + (i64)(u32)(t1 >> 32);
    diy_fp_multiply_r.e = x.e + y.e + 64;
    if (normalize) {
      {
        if (((i64)(u32)(diy_fp_multiply_r.f >> 32) & C_1_SHL_31) == 0) {
          diy_fp_multiply_r.f += diy_fp_multiply_r.f;
          --diy_fp_multiply_r.e;
        }
      }
    }
    return diy_fp_multiply_r;
  }
};
ufpcreal::TDIY_FP diy_fp_multiply(const ufpcreal::TDIY_FP& x, const ufpcreal::TDIY_FP& y, Bool normalize) {
  diy_fp_multiply_F f_{x, y, normalize};
  return f_.run();
}

// ***************************************************************************
// * diy_fp_cached_power10
// *
// * The main purpose of this routine is to return normalized correctly rounded
// * DIY-floating-point approximation of the power of 10, which has to be used
// * by the Grisu1 as a scaling factor, intended to shift a binary exponent of
// * the original number into selected [ alpha .. gamma ] range.
// *
// * This routine is also usable as a helper during ASCII -> float conversion,
// * so the range of cached powers is slightly extended beyond the requirements
// * of the Grisu1.
// *
// * Used by:
// *   [all] float<->ASCII
// *
// ***************************************************************************
void diy_fp_cached_power10(i16 exp10, ufpcreal::TDIY_FP_Power_of_10& factor) {
  constexpr int C_PWR10_DELTA = 18;
  constexpr int C_PWR10_COUNT = 50;
  i16 i;
  i16 xmul;
  i16 inod;
  i16 min10;
  ufpcreal::TDIY_FP_Power_of_10 A;
  i8 cx;
  // find non-sparse index
  min10 = ufpcreal::pc.diy_fp_cached_power10_base[0].e10 + ufpcreal::pc.diy_fp_cached_power10_factor_minus[1].e10;
  if (exp10 <= min10) {
    i = 0;
  } else {
    i = (exp10 - min10) / C_PWR10_DELTA;
    if (i * C_PWR10_DELTA + min10 != exp10) {
      ++i;
    }
    // round-up
    if (i > 49) {
      i = 49;
    }
  }
  // generate result
  inod = i % 10;
  xmul = i / 10 - 2;
  if (xmul == 0) {
    // base
    factor = ufpcreal::pc.diy_fp_cached_power10_base[inod];
    return;
  }
  // surrogate
  A = ufpcreal::pc.diy_fp_cached_power10_base[inod];
  if (xmul > 0) {
    --xmul;
    factor.e10 = A.e10 + ufpcreal::pc.diy_fp_cached_power10_factor_plus[xmul].e10;
    if (A.e10 != 0) {
      factor.c_ = ufpcreal::diy_fp_multiply(A.c_, ufpcreal::pc.diy_fp_cached_power10_factor_plus[xmul].c_, true);
    } else {
      // exact
      factor.c_ = ufpcreal::pc.diy_fp_cached_power10_factor_plus[xmul].c_;
      return;
    }
  } else {
    xmul = -(xmul + 1);
    factor.e10 = A.e10 + ufpcreal::pc.diy_fp_cached_power10_factor_minus[xmul].e10;
    if (A.e10 != 0) {
      factor.c_ = ufpcreal::diy_fp_multiply(A.c_, ufpcreal::pc.diy_fp_cached_power10_factor_minus[xmul].c_, true);
    } else {
      // exact
      factor.c_ = ufpcreal::pc.diy_fp_cached_power10_factor_minus[xmul].c_;
      return;
    }
  }
  // adjust mantissa
  cx = ufpcreal::pc.diy_fp_cached_power10_corrector[i];
  if (cx != 0) {
    factor.c_.f += (i64)cx;
  }
}

// ==========================================================================*
// *                                                                          *
// *                              Float -> ASCII                              *
// *                                                                          *
// *==========================================================================
struct str_real_F {
  i16 min_width;
  i16 frac_digits;
  double v_;
  ufpcreal::TReal_Type real_type;
  rt::PStr<255>& str;
  ufpcreal::TDIY_FP w;
  ufpcreal::TDIY_FP D;
  ufpcreal::TDIY_FP_Power_of_10 c_mk;
  i16 n;
  i16 mk;
  i16 dot_pos;
  i16 n_digits_exp;
  i16 n_digits_need;
  i16 n_digits_have;
  i16 n_digits_req;
  i16 n_digits_sci;
  Bool minus;
  u64 fl;
  u64 one_maskl;
  i16 one_e;
  u32 one_mask;
  u32 f;
  ufpcreal::TAsciiDigits buf;
  static constexpr int C_FRAC2_BITS = 52;
  static constexpr int C_EXP2_BIAS = 1023;
  static constexpr int C_DIY_FP_Q = 64;
  static constexpr int C_GRISU_ALPHA = -61;
  static constexpr int C_GRISU_GAMMA = 0;
  static constexpr int C_EXP2_SPECIAL = 2047;
  static constexpr i64 C_MANT2_INTEGER = 4503599627370496LL;
  static constexpr int C_MAX_WIDTH = 255;
  static constexpr int C_NO_MIN_WIDTH = -32767;
  // This file isolates platform-specific routines which perform packing and
  // unpacking of ValReal FP values during float <-> ASCII conversions.
  // These routines, mostly, were gathered from various places of FPC RTL.
  // ****************************************************************************
  // Note about inlining: since unpack_float is used only once in str_real,
  // it can be safely inlined; however pack_float is used several times in
  // val_real, so its inlining does not seem practical, except of the case
  // when this procedure simply calls the SoftFPU implementation.
  // ---------------------------------------------------------------------
  // single; format [MSB]: 1 sign bit, 8 bit exponent, 23 bit mantissa
  // ---------------------------------------------------------------------
  // ---------------------------------------------------------------------
  // double; format [MSB]: 1 sign bit, 11 bit exponent, 52 bit mantissa
  // ---------------------------------------------------------------------
  ufpcreal::TDIY_FP unpack_float(double f, Bool& minus) {
    ufpcreal::TSplitFloat doublebits;
    ufpcreal::TDIY_FP unpack_float_r;
    doublebits.f = f;
    minus = (doublebits.b[7] & 128) != 0;
    unpack_float_r.e = (i64)(doublebits.w[3] >> 4) & 2047;
    unpack_float_r.f = doublebits.l & 4503599627370495LL;
    return unpack_float_r;
  }
  // -------------------------------------------------------
  // | gen_digits_32 [local]
  // | gen_digits_64 [local] (used only for float64..float128 -> ASCII)
  // |
  // | These routines perform conversion of 32-bit/64-bit unsigned integer
  // | to the sequence of byte-sized decimal digits.
  // |
  // *-------------------------------------------------------
  i16 gen_digits_32(ufpcreal::TAsciiDigits& buf, i16 pos, u32 x, Bool pad_9zero) {
    i16 n;
    u32 m;
    u32 z;
    i16 gen_digits_32_r;
    // Calculate amount of digits
    if ((i64)x == 0) {
      // emit nothing if padding is not required
      n = 0;
    } else {
      n = rt::shr64(((i64)ufpcreal::BSRdword(x) + 1) * 1233, 12);
      if ((i64)x >= (i64)ufpcreal::pc.gen_digits_32_digits[n]) {
        ++n;
      }
    }
    if (pad_9zero && n < 9) {
      n = 9;
    }
    gen_digits_32_r = n;
    // Emit digits
    m = x;
    while (n > 0) {
      --n;
      if ((i64)m != 0) {
        z = (i64)m / 10;
        buf[pos + n] = (i64)m - (i64)z * 10;
        m = z;
      } else {
        buf[pos + n] = 0;
      }
    }
    return gen_digits_32_r;
  }
  i16 gen_digits_64(ufpcreal::TAsciiDigits& buf, i16 pos, u64 x, Bool pad_19zero) {
    i16 n_digits;
    u64 temp;
    u32 splitl;
    u32 splitm;
    u32 splith;
    i16 gen_digits_64_r;
    // Split X into 3 unsigned 32-bit integers; lower two should be less than 10 digits long
    if (x < 1000000000) {
      splith = 0;
      splitm = 0;
      splitl = x;
    } else {
      temp = x / 1000000000;
      splitl = x - (i64)temp * 1000000000;
      if (temp < 1000000000) {
        splith = 0;
        splitm = temp;
      } else {
        splith = temp / 1000000000;
        splitm = (i64)(u32)(temp) - (i64)splith * 1000000000;
      }
    }
    // Generate digits
    n_digits = gen_digits_32(buf, pos, splith, false);
    if (pad_19zero && n_digits == 0) {
      // at most 18 digits expected from splitm and splitl, so add one more
      buf[pos] = 0;
      n_digits = 1;
    }
    n_digits += gen_digits_32(buf, pos + n_digits, splitm, n_digits != 0);
    n_digits += gen_digits_32(buf, pos + n_digits, splitl, n_digits != 0);
    gen_digits_64_r = n_digits;
    return gen_digits_64_r;
  }
  // -------------------------------------------------------
  // | round_digits [local]
  // |
  // | Performs digit sequence rounding, returns decimal point correction.
  // |
  // *-------------------------------------------------------
  i16 round_digits(ufpcreal::TAsciiDigits& buf, i16& n_current, i16 n_max, Bool half_round_to_even) {
    i16 n;
    u8 dig_round;
    u8 dig_sticky;
    i16 i;
    i16 round_digits_r;
    round_digits_r = 0;
    n = n_current;
    n_current = n_max;
    // Get round digit
    dig_round = buf[n_max];
    // Detect if rounding-up the second last digit turns the "dig_round"
    // into "5"; also make sure we have at least 1 digit between "dig_round"
    // and the second last.
    if (!half_round_to_even) {
      if (dig_round == 4 && n_max < n - 3) {
        if (buf[n - 2] >= 8) {
          // somewhat arbitrary..
          // check for only "9" are in between
          i = n - 2;
          do {
            --i;
          } while (!(i == n_max || buf[i] != 9));
          if (i == n_max) {
            // force round-up
            dig_round = 9;
          }
        }
      }
    }
    if (dig_round < 5) {
      return round_digits_r;
    }
    // Handle "round half to even" case
    if (dig_round == 5 && half_round_to_even && (n_max == 0 || (buf[n_max - 1] & 1) == 0)) {
      // even and a half: check if exactly the half
      dig_sticky = 0;
      while (n > n_max + 1 && dig_sticky == 0) {
        --n;
        dig_sticky = buf[n];
      }
      if (dig_sticky == 0) {
        return round_digits_r;
      }
    }
    // Round-up
    while (n_max > 0) {
      --n_max;
      ++buf[n_max];
      if (buf[n_max] < 10) {
        // no more overflow: stop now
        n_current = n_max + 1;
        return round_digits_r;
      }
    }
    // Overflow out of the 1st digit, all n_max digits became 0
    buf[0] = 1;
    n_current = 1;
    round_digits_r = 1;
    return round_digits_r;
  }
  // -------------------------------------------------------
  // | do_fillchar [local]
  // |
  // | Fills string region with certain character.
  // |
  // *-------------------------------------------------------
  void do_fillchar(rt::PStr<255>& str, i16 pos, i16 count, Char c_) {
    rt::fill(&str[pos], count, (int)c_);
  }
  // -------------------------------------------------------
  // | try_return_fixed [local]
  // |
  // | This routine tries to format the number in the fixed-point representation.
  // | If the resulting string is estimated to be too long to fit into shortstring,
  // | routine returns FALSE giving the caller a chance to return the exponential
  // | representation.
  // | Otherwise, it returns TRUE.
  // |
  // | Not implemented [and why to do it at all?]:
  // |     Here also a good place to limit the fixed point formatting by exponent
  // |     range, falling back to exponential notation (just return FALSE).
  // |
  // *-------------------------------------------------------
  Bool try_return_fixed(rt::PStr<255>& str, Bool minus, const ufpcreal::TAsciiDigits& digits, i16 n_digits_have, i16 fixed_dot_pos, i16 min_width, i16 frac_digits) {
    Bool rounded;
    ufpcreal::TAsciiDigits temp_round;
    i16 i;
    i16 j;
    i16 len;
    i16 cut_digits_at;
    i16 n_spaces;
    i16 n_spaces_max;
    i16 n_before_dot;
    i16 n_before_dot_pad0;
    i16 n_after_dot_pad0;
    i16 n_after_dot;
    i16 n_tail_pad0;
    Bool try_return_fixed_r;
    try_return_fixed_r = false;
    // Round digits if necessary
    rounded = false;
    cut_digits_at = fixed_dot_pos + frac_digits;
    if (cut_digits_at < 0) {
      // zero
      n_digits_have = 0;
    } else if (cut_digits_at < n_digits_have) {
      // round digits
      if (n_digits_have > 0) {
        rt::move(&digits, &temp_round, n_digits_have * 1);
      }
      fixed_dot_pos += round_digits(temp_round, n_digits_have, cut_digits_at, false);
      rounded = true;
    }
    // Before dot: digits, pad0
    if (fixed_dot_pos <= 0 || n_digits_have == 0) {
      n_before_dot = 0;
      n_before_dot_pad0 = 1;
    } else if (fixed_dot_pos > n_digits_have) {
      n_before_dot = n_digits_have;
      n_before_dot_pad0 = fixed_dot_pos - n_digits_have;
    } else {
      n_before_dot = fixed_dot_pos;
      n_before_dot_pad0 = 0;
    }
    // After dot: pad0, digits, pad0
    if (fixed_dot_pos < 0) {
      n_after_dot_pad0 = -fixed_dot_pos;
    } else {
      n_after_dot_pad0 = 0;
    }
    if (n_after_dot_pad0 > frac_digits) {
      n_after_dot_pad0 = frac_digits;
    }
    n_after_dot = n_digits_have - n_before_dot;
    n_tail_pad0 = frac_digits - n_after_dot - n_after_dot_pad0;
    // Estimate string length
    len = (int)minus + n_before_dot + n_before_dot_pad0;
    if (frac_digits > 0) {
      len += n_after_dot_pad0 + n_after_dot + n_tail_pad0 + 1;
    }
    n_spaces_max = C_MAX_WIDTH - len;
    if (n_spaces_max < 0) {
      return try_return_fixed_r;
    }
    // Calculate space-padding length
    n_spaces = min_width - len;
    if (n_spaces > n_spaces_max) {
      n_spaces = n_spaces_max;
    }
    if (n_spaces > 0) {
      len += n_spaces;
    }
    // Allocate storage
    rt::setlength(str, len);
    i = 1;
    // Leading spaces
    if (n_spaces > 0) {
      do_fillchar(str, i, n_spaces, ' ');
      i += n_spaces;
    }
    // Sign
    if (minus) {
      str[i] = '-';
      ++i;
    }
    // Integer significant digits
    j = 0;
    if (rounded) {
      while (n_before_dot > 0) {
        str[i] = (Char)(temp_round[j] + 48);
        ++i;
        ++j;
        --n_before_dot;
      }
    } else {
      while (n_before_dot > 0) {
        str[i] = (Char)(digits[j] + 48);
        ++i;
        ++j;
        --n_before_dot;
      }
    }
    // Integer 0-padding
    if (n_before_dot_pad0 > 0) {
      do_fillchar(str, i, n_before_dot_pad0, '0');
      i += n_before_dot_pad0;
    }
    if (frac_digits != 0) {
      // Dot
      str[i] = '.';
      ++i;
      // Pre-fraction 0-padding
      if (n_after_dot_pad0 > 0) {
        do_fillchar(str, i, n_after_dot_pad0, '0');
        i += n_after_dot_pad0;
      }
      // Fraction significant digits
      if (rounded) {
        while (n_after_dot > 0) {
          str[i] = (Char)(temp_round[j] + 48);
          ++i;
          ++j;
          --n_after_dot;
        }
      } else {
        while (n_after_dot > 0) {
          str[i] = (Char)(digits[j] + 48);
          ++i;
          ++j;
          --n_after_dot;
        }
      }
      // Tail 0-padding
      if (n_tail_pad0 > 0) {
        do_fillchar(str, i, n_tail_pad0, '0');
      }
    }
    try_return_fixed_r = true;
    return try_return_fixed_r;
  }
  // -------------------------------------------------------
  // | return_exponential [local]
  // |
  // | Formats the number in the exponential representation.
  // |
  // *-------------------------------------------------------
  void return_exponential(rt::PStr<255>& str, Bool minus, const ufpcreal::TAsciiDigits& digits, i16 n_digits_have, i16 n_digits_req, i16 d_exp, i16 n_digits_exp, i16 min_width) {
    Bool e_minus;
    i16 i;
    i16 j;
    i16 len;
    i16 n_exp;
    i16 n_spaces;
    i16 n_spaces_max;
    ufpcreal::TAsciiDigits buf_exp;
    // Prepare exponent
    e_minus = d_exp < 0;
    if (e_minus) {
      d_exp = -d_exp;
    }
    n_exp = gen_digits_32(buf_exp, 0, d_exp, false);
    if (n_exp <= n_digits_exp) {
      len = n_digits_exp;
    } else {
      len = n_exp;
    }
    // Estimate string length
    len += 1 + n_digits_req + 1 + 1;
    if (n_digits_req > 1) {
      ++len;
    }
    // dot
    // Calculate space-padding length
    n_spaces_max = C_MAX_WIDTH - len;
    n_spaces = min_width - len;
    if (n_spaces > n_spaces_max) {
      n_spaces = n_spaces_max;
    }
    if (n_spaces > 0) {
      len += n_spaces;
    }
    // Allocate storage
    rt::setlength(str, len);
    i = 1;
    // Leading spaces
    if (n_spaces > 0) {
      do_fillchar(str, i, n_spaces, ' ');
      i += n_spaces;
    }
    // Sign
    if (minus) {
      str[i] = '-';
    } else {
      str[i] = ' ';
    }
    ++i;
    // Integer part
    if (n_digits_have > 0) {
      str[i] = (Char)(digits[0] + 48);
    } else {
      str[i] = '0';
    }
    ++i;
    // Dot
    if (n_digits_req > 1) {
      str[i] = '.';
      ++i;
    }
    // Fraction significant digits
    j = 1;
    while (j < n_digits_have && j < n_digits_req) {
      str[i] = (Char)(digits[j] + 48);
      ++i;
      ++j;
    }
    // Fraction 0-padding
    j = n_digits_req - j;
    if (j > 0) {
      do_fillchar(str, i, j, '0');
      i += j;
    }
    // Exponent designator
    str[i] = 'E';
    ++i;
    // Exponent sign
    if (e_minus) {
      str[i] = '-';
    } else {
      str[i] = '+';
    }
    ++i;
    // Exponent 0-padding
    j = n_digits_exp - n_exp;
    if (j > 0) {
      do_fillchar(str, i, j, '0');
      i += j;
    }
    // Exponent digits
    for (rt::Up f1(j, 0, n_exp - 1); f1.go; f1.next()) {
      str[i] = (Char)(buf_exp[j] + 48);
      ++i;
    }
  }
  // -------------------------------------------------------
  // | return_special [local]
  // |
  // | This routine formats one of special results.
  // |
  // *-------------------------------------------------------
  void return_special(rt::PStr<255>& str, i16 sign, const rt::PStr<255>& spec, i16 min_width) {
    i16 i;
    i16 slen;
    i16 len;
    i16 n_spaces;
    i16 n_spaces_max;
    slen = spec.len;
    if (sign == 0) {
      len = slen;
    } else {
      len = slen + 1;
    }
    n_spaces_max = C_MAX_WIDTH - len;
    // Calculate space-padding length
    n_spaces = min_width - len;
    if (n_spaces > n_spaces_max) {
      n_spaces = n_spaces_max;
    }
    if (n_spaces > 0) {
      len += n_spaces;
    }
    // Allocate storage
    rt::setlength(str, len);
    i = 1;
    // Leading spaces
    if (n_spaces > 0) {
      do_fillchar(str, i, n_spaces, ' ');
      i += n_spaces;
    }
    // Sign
    if (sign != 0) {
      if (sign > 0) {
        str[i] = '+';
      } else {
        str[i] = '-';
      }
      ++i;
    }
    // Special
    while (slen > 0) {
      str[i + slen - 1] = spec[slen];
      --slen;
    }
  }
  // -------------------------------------------------------
  // | count_leading_zero [local]
  // |
  // | Counts number of 0-bits at most significant bit position.
  // |
  // *-------------------------------------------------------
  i16 count_leading_zero(u64 X) {
    i16 count_leading_zero_r;
    count_leading_zero_r = 63 - (i64)ufpcreal::BSRqword(X);
    return count_leading_zero_r;
  }
  // -------------------------------------------------------
  // | k_comp [local]
  // |
  // | Calculates the exp10 of a factor required to bring the binary exponent
  // | of the original number into selected [ alpha .. gamma ] range:
  // |     result := ceiling[ ( alpha - e ) * log10(2) ]
  // |
  // *-------------------------------------------------------
  i16 k_comp(i16 e, i16 alpha) {
    double dexp;
    i16 x;
    i16 n;
    i16 k_comp_r;
    x = alpha - e;
    dexp = (double)x * ufpcreal::pc.k_comp_D_LOG10_2;
    // ceil( dexp )
    n = rt::trunc_(dexp);
    if (x > 0) {
      if (dexp != (double)n) {
        ++n;
      }
    }
    // round-up
    k_comp_r = n;
    return k_comp_r;
  }
  void run() {
    // Limit parameters
    if (frac_digits > 216) {
      frac_digits = 216;
    }
    // Delphi compatible
    if (min_width <= C_NO_MIN_WIDTH) {
      min_width = -1;
    } else if (min_width < 0) {
      min_width = 0;
    } else if (min_width > C_MAX_WIDTH) {
      min_width = C_MAX_WIDTH;
    }
    // Format profile: select "n_digits_need" and "n_digits_exp"
    n_digits_req = ufpcreal::pc.float_format[real_type].nDig_mantissa;
    n_digits_exp = ufpcreal::pc.float_format[real_type].nDig_exp10;
    // number of digits to be calculated by Grisu
    n_digits_need = ufpcreal::pc.float_format[ufpcreal::RT_S64REAL].nDig_mantissa;
    if (n_digits_req < n_digits_need) {
      n_digits_need = n_digits_req;
    }
    // number of mantissa digits to be printed in exponential notation
    if (min_width < 0) {
      n_digits_sci = n_digits_req;
    } else {
      n_digits_sci = min_width - 1 - 1 - 1 - 1 - n_digits_exp;
      if (n_digits_sci < 2) {
        n_digits_sci = 2;
      }
      // at least 2 digits
      if (n_digits_sci > n_digits_req) {
        n_digits_sci = n_digits_req;
      }
    }
    // Float -> DIY_FP
    w = unpack_float(v_, minus);
    // Handle Zero
    if (w.e == 0 && w.f == 0) {
      buf[0] = 0;
      // to avoid "warning: uninitialized"
      if (frac_digits >= 0) {
        if (try_return_fixed(str, minus, buf, 0, 1, min_width, frac_digits)) {
          return;
        }
      }
      return_exponential(str, minus, buf, 0, n_digits_sci, 0, n_digits_exp, min_width);
      return;
    }
    // Handle specials
    if (w.e == C_EXP2_SPECIAL) {
      if (min_width < 0) {
        // backward compat..
        min_width = ufpcreal::pc.float_format[real_type].nDig_mantissa + ufpcreal::pc.float_format[real_type].nDig_exp10 + 4;
      }
      n = 1 - (int)minus * 2;
      // default special sign [-1|+1]
      if (w.f == 0) {
        // Inf
        return_special(str, n, rt::PStr<255>(rt::sv(ufpcreal::pc.C_STR_INF)), min_width);
      } else {
        // NaN [also pseudo-NaN, pseudo-Inf, non-normal for floatx80]
        n = 0;
        return_special(str, n, rt::PStr<255>(rt::sv(ufpcreal::pc.C_STR_QNAN)), min_width);
      }
      return;
    }
    // Handle denormals
    if (w.e != 0) {
      // normal
      w.f = w.f | C_MANT2_INTEGER;
      n = 11;
    } else {
      // denormal
      n = count_leading_zero(w.f);
      ++w.e;
    }
    // Final normalization
    w.f = rt::shl64(w.f, n);
    w.e -= C_EXP2_BIAS + n + C_FRAC2_BITS;
    // 1. Find the normalized "c_mk = f_c * 2^e_c" such that "alpha <= e_c + e_w + q <= gamma"
    // 2. Define "V = D * 10^k": multiply the input number by "c_mk", do not normalize to land into [ alpha .. gamma ]
    // 3. Generate digits ( n_digits_need + "round" )
    if (C_GRISU_ALPHA <= w.e && w.e <= C_GRISU_GAMMA) {
      // no scaling required
      D = w;
      c_mk.e10 = 0;
    } else {
      mk = k_comp(w.e, C_GRISU_ALPHA);
      ufpcreal::diy_fp_cached_power10(mk, c_mk);
      // Let "D = f_D * 2^e_D := w (*) c_mk"
      if (c_mk.e10 == 0) {
        D = w;
      } else {
        D = ufpcreal::diy_fp_multiply(w, c_mk.c_, false);
      }
    }
    // Generate digits: integer part
    n_digits_have = gen_digits_64(buf, 0, rt::shr64(D.f, -D.e), false);
    dot_pos = n_digits_have;
    // Generate digits: fractional part
    f = 0;
    // "sticky" digit
    if (D.e < 0) {
      do {
        // MOD by ONE
        one_e = D.e;
        one_maskl = rt::shl64(1, -D.e) - 1;
        fl = D.f & one_maskl;
        // 64-bit loop
        while (one_e < -29 && n_digits_have < n_digits_need + 1 && fl != 0) {
          // f := f * 5;
          fl += rt::shl64(fl, 2);
          // one := one / 2
          one_maskl = rt::shr64(one_maskl, 1);
          ++one_e;
          // DIV by one
          buf[n_digits_have] = rt::shr64(fl, -one_e);
          // MOD by one
          fl = fl & one_maskl;
          // next
          ++n_digits_have;
        }
        if (n_digits_have >= n_digits_need + 1) {
          // only "sticky" digit remains
          f = (int)(fl != 0);
          break;
        }
        one_mask = (u32)(one_maskl);
        f = (u32)(fl);
        // 32-bit loop
        while (n_digits_have < n_digits_need + 1 && (i64)f != 0) {
          // f := f * 5;
          f += rt::shlu(f, 2);
          // one := one / 2
          one_mask = rt::shru(one_mask, 1);
          ++one_e;
          // DIV by one
          buf[n_digits_have] = rt::shru(f, -one_e);
          // MOD by one
          f = (i64)f & (i64)one_mask;
          // next
          ++n_digits_have;
        }
      } while (!true);
    }
    // Append "sticky" digit if any
    if ((i64)f != 0 && n_digits_have >= n_digits_need + 1) {
      // single "<>0" digit is enough
      n_digits_have = n_digits_need + 2;
      buf[n_digits_need + 1] = 1;
    }
    // Round to n_digits_need using "roundTiesToEven"
    if (n_digits_have > n_digits_need) {
      dot_pos += round_digits(buf, n_digits_have, n_digits_need, true);
    }
    // Generate output
    if (frac_digits >= 0) {
      if (try_return_fixed(str, minus, buf, n_digits_have, dot_pos - c_mk.e10, min_width, frac_digits)) {
        return;
      }
    }
    if (n_digits_have > n_digits_sci) {
      dot_pos += round_digits(buf, n_digits_have, n_digits_sci, false);
    }
    return_exponential(str, minus, buf, n_digits_have, n_digits_sci, dot_pos - c_mk.e10 - 1, n_digits_exp, min_width);
  }
};
void str_real(i16 min_width, i16 frac_digits, double v_, ufpcreal::TReal_Type real_type, rt::PStr<255>& str) {
  str_real_F f_{min_width, frac_digits, v_, real_type, str};
  f_.run();
}

// **************************************************************************
void str_real_iso(i32 len, i32 f, double d, ufpcreal::TReal_Type real_type, rt::PStr<255>& s) {
  i16 i;
  ufpcreal::str_real(len, f, d, real_type, s);
  for (rt::Down f2(i, s.len, 1); f2.go; f2.next()) {
    if (s[i] == 'E') {
      s[i] = 'e';
      break;
    }
  }
}

// ==========================================================================*
// *                                                                          *
// *                              ASCII -> Float                              *
// *                                                                          *
// *==========================================================================
struct val_real_F {
  const rt::PStr<255>& src;
  i64& err_pos;
  Char a;
  u64 mantissa;
  u64 bit_round;
  u64 bit_round_mask;
  i16 dig_num;
  i16 exp10;
  i16 overflow;
  i16 n;
  i16 src_pos;
  i16 src_len;
  i32 exp_read;
  i32 exp_temp;
  u8 b;
  u8 dig_round;
  u8 dig_sticky;
  Bool minus;
  Bool exp_minus;
  Bool special;
  ufpcreal::TDIY_FP_Power_of_10 C_;
  ufpcreal::TDIY_FP D;
  double val_real_r;
  static constexpr int C_MAX_DIGITS_ACCEPTED = 19;
  static constexpr int C_EXP10_OVER = 1000;
  static constexpr int C_DIY_FP_Q = 64;
  static constexpr int C_FRAC2_BITS = 52;
  static constexpr int C_EXP2_BIAS = 1023;
  static constexpr int C_EXP2_SPECIAL = 2047;
  static constexpr int C_DIY_SHR_TO_FLT = 11;
  static constexpr int C_DIY_EXP_TO_FLT = 1086;
  static constexpr int C_DIY_ROUND_BIT = 1024;
  static constexpr int C_DIY_ROUND_MASK = 4095;
  static constexpr i64 C_FLT_INT_BIT = 4503599627370496LL;
  static constexpr i64 C_FLT_FRAC_MASK = 4503599627370495LL;
  static constexpr int C_FLT_MANT_INF = 0;
  static constexpr i64 C_FLT_MANT_QNAN = 2251799813685248LL;
  // This file isolates platform-specific routines which perform packing and
  // unpacking of ValReal FP values during float <-> ASCII conversions.
  // These routines, mostly, were gathered from various places of FPC RTL.
  // ****************************************************************************
  // Note about inlining: since unpack_float is used only once in str_real,
  // it can be safely inlined; however pack_float is used several times in
  // val_real, so its inlining does not seem practical, except of the case
  // when this procedure simply calls the SoftFPU implementation.
  // ---------------------------------------------------------------------
  // single; format [MSB]: 1 sign bit, 8 bit exponent, 23 bit mantissa
  // ---------------------------------------------------------------------
  // ---------------------------------------------------------------------
  // double; format [MSB]: 1 sign bit, 11 bit exponent, 52 bit mantissa
  // ---------------------------------------------------------------------
  void pack_float(double& f, Bool minus, i16 exp, u64 m) {
    ufpcreal::TSplitFloat_1 doublebits;
    doublebits.l = m;
    doublebits.w[3] = doublebits.w[3] + rt::shl64(exp & 2047, 4);
    if (minus) {
      doublebits.b[7] = doublebits.b[7] | 128;
    }
    f = doublebits.f;
  }
  // -------------------------------------------------------
  // | factor_10_inexact [local]
  // |
  // | Calculates an arbitrary normalized power of 10 required for final scaling.
  // | The result of this calculation may be off by several ulp's from exact.
  // |
  // | Returns an overflow/underflow status:
  // |    "<0": underflow
  // |    "=0": ok
  // |    ">0": overflow
  // |
  // *-------------------------------------------------------
  i16 factor_10_inexact(i16 exp10, ufpcreal::TDIY_FP_Power_of_10& C_) {
    i16 i;
    ufpcreal::TDIY_FP_Power_of_10 a;
    ufpcreal::TDIY_FP_Power_of_10 b;
    i16 factor_10_inexact_r;
    ufpcreal::diy_fp_cached_power10(exp10, a);
    i = a.e10 - exp10;
    if (i < 0) {
      factor_10_inexact_r = 1;
      // overflow
      return factor_10_inexact_r;
    }
    if (i > 17) {
      factor_10_inexact_r = -1;
      // underflow
      return factor_10_inexact_r;
    }
    b = ufpcreal::pc.factor_10_inexact_factor[i];
    if (b.e10 == 0) {
      C_ = a;
    } else if (a.e10 == 0) {
      C_ = b;
    } else {
      C_.c_ = ufpcreal::diy_fp_multiply(a.c_, b.c_, true);
      C_.e10 = exp10;
    }
    factor_10_inexact_r = 0;
    return factor_10_inexact_r;
  }
  // -------------------------------------------------------
  // | add_digit [local]
  // |
  // | This helper routine performs next digit addition:
  // |     X := X * 10 + digit
  // |
  // *-------------------------------------------------------
  // -------------------------------------------------------
  // | count_leading_zero [local] <<<duplicate>>>
  // |
  // | Counts number of 0-bits at most significant bit position.
  // |
  // *-------------------------------------------------------
  i16 count_leading_zero(u64 X) {
    i16 count_leading_zero_r;
    count_leading_zero_r = 63 - (i64)ufpcreal::BSRqword(X);
    return count_leading_zero_r;
  }
  // -------------------------------------------------------
  // | match_special [local]
  // |
  // | Routine compares source string tail with the string representing
  // | one of special values: Inf | QNaN | SNaN
  // |
  // *-------------------------------------------------------
  Bool match_special(i16 src_pos, const rt::PStr<255>& src, const rt::PStr<255>& spec) {
    i16 sl;
    i16 xl;
    Bool match_special_r;
    match_special_r = false;
    xl = src.len;
    sl = spec.len;
    if (sl != xl - src_pos + 1) {
      return match_special_r;
    }
    do {
      if (rt::upcase(src[xl]) != rt::upcase(spec[sl])) {
        return match_special_r;
      }
      --xl;
      --sl;
    } while (!(sl <= 0));
    match_special_r = true;
    return match_special_r;
  }
  double run() {
    err_pos = 1;
    src_pos = 1;
    src_len = src.len;
    // Pre-initialize result
    pack_float(val_real_r, false, 0, 0);
    // search for a sign skipping leading spaces
    minus = false;
    while (src_pos <= src_len) {
      a = src[src_pos];
      switch (a) {
      case '+': {
        ++src_pos;
        goto brk1;
        break;
      }
      case '-': {
        minus = true;
        ++src_pos;
        goto brk1;
        break;
      }
      default: {
        if (a != ' ') {
          goto brk1;
        }
        break;
      }
      }
      ++src_pos;
    }
    brk1:;
    if (src_pos > src_len) {
      // syntax: nothing to evaluate
      err_pos = src_pos;
      return val_real_r;
    }
    // handle specials
    switch (src[src_pos]) {
    case '0' ... '9': case '.': case 'E': case 'e': {
      special = false;
      break;
    }
    default: {
      special = true;
      break;
    }
    }
    if (special) {
      mantissa = C_FLT_MANT_INF;
      if (!match_special(src_pos, src, rt::PStr<255>(rt::sv(ufpcreal::pc.C_STR_INF)))) {
        if (match_special(src_pos, src, rt::PStr<255>(rt::sv(ufpcreal::pc.C_STR_QNAN)))) {
          minus = true;
          mantissa = C_FLT_MANT_QNAN;
        } else {
          special = false;
        }
      }
      if (special) {
        pack_float(val_real_r, minus, C_EXP2_SPECIAL, mantissa);
        src_pos = 0;
      }
      err_pos = src_pos;
      return val_real_r;
    }
    // consume mantissa digits skipping leading zeroes
    // empty mantissa ("0.E#", ".0E#", ".E#", "E#") is allowed at least in D5
    mantissa = 0;
    dig_num = 0;
    exp10 = 0;
    dig_round = 0;
    dig_sticky = 0;
    // leading zero loop
    while (src_pos <= src_len && src[src_pos] == '0') {
      ++src_pos;
    }
    // integer part loop
    while (src_pos <= src_len) {
      a = src[src_pos];
      if (a < '0' || a > '9') {
        break;
      }
      b = a - 48;
      if (dig_num < C_MAX_DIGITS_ACCEPTED) {
        // normal digit
        mantissa += rt::shl64(mantissa, 3) + mantissa + b;
      } else {
        // over-required digits: use them for rounding later
        if (dig_num == C_MAX_DIGITS_ACCEPTED) {
          dig_round = b;
        } else {
          dig_sticky = dig_sticky | b;
        }
        // just "<>0" to judge "round to even" case later
        ++exp10;
      }
      ++dig_num;
      ++src_pos;
    }
    // fraction part
    if (src_pos <= src_len && src[src_pos] == '.') {
      // skip dot
      ++src_pos;
      // leading zero loop, if integer part was 0
      if (dig_num == 0) {
        while (src_pos <= src_len && src[src_pos] == '0') {
          --exp10;
          // move the dot to the left
          ++src_pos;
        }
      }
      // fraction part loop
      while (src_pos <= src_len) {
        a = src[src_pos];
        if (a < '0' || a > '9') {
          break;
        }
        b = a - 48;
        if (dig_num < C_MAX_DIGITS_ACCEPTED) {
          // normal digit
          mantissa += rt::shl64(mantissa, 3) + mantissa + b;
          --exp10;
        } else {
          // over-required digits: use them for rounding later
          if (dig_num == C_MAX_DIGITS_ACCEPTED) {
            dig_round = b;
          } else {
            dig_sticky = dig_sticky | b;
          }
        }
        ++dig_num;
        ++src_pos;
      }
    }
    // round digits
    if (dig_round == 5 && dig_sticky == 0 && (mantissa & 1) == 0) {
      // need to "round to even", and already even..
      --dig_round;
    }
    // ..so force no round-up
    if (dig_round >= 5) {
      // round-up
      ++mantissa;
    }
    // consume exponent digits
    exp_read = 0;
    if (src_pos <= src_len) {
      exp_minus = false;
      switch (src[src_pos]) {
      case 'e': case 'E': {
        ;
        break;
      }
      default: {
        // syntax: "E" expected
        err_pos = src_pos;
        return val_real_r;
        break;
      }
      }
      ++src_pos;
      if (src_pos > src_len) {
        // syntax: empty exponent
        err_pos = src_pos;
        return val_real_r;
      }
      switch (src[src_pos]) {
      case '+': {
        ++src_pos;
        break;
      }
      case '-': {
        exp_minus = true;
        ++src_pos;
        break;
      }
      }
      while (src_pos <= src_len) {
        a = src[src_pos];
        if (a < '0' || a > '9') {
          // syntax: bad digit
          err_pos = src_pos;
          return val_real_r;
        }
        if (exp_read < 100000) {
          exp_read += (i64)rt::shls(exp_read, 3) + exp_read + a - 48;
        }
        // else just syntax check
        ++src_pos;
      }
      if (exp_minus) {
        exp_read = -(i64)exp_read;
      }
    }
    exp_temp = (i64)exp_read + exp10;
    if (exp_read >= 100000 || exp_temp >= C_EXP10_OVER) {
      exp10 = C_EXP10_OVER;
    } else if (exp_read <= -100000 || exp_temp <= -1000) {
      exp10 = -1000;
    } else {
      exp10 = exp_temp;
    }
    // nothing should remain in the "src" here
    if (src_pos <= src_len) {
      err_pos = src_pos;
      return val_real_r;
    }
    // zero [or negative exponent overflow]
    if (mantissa == 0 || exp10 <= -1000) {
      pack_float(val_real_r, minus, 0, 0);
      // +0|-0
      err_pos = 0;
      return val_real_r;
    }
    if (exp10 >= C_EXP10_OVER) {
      // exponent overflowed -> return Inf
      overflow = 1;
    } else {
      // make DIY_FP
      n = count_leading_zero(mantissa);
      D.f = rt::shl64(mantissa, n);
      D.e = -n;
      // get factor
      overflow = factor_10_inexact(exp10, C_);
    }
    if (overflow == 0) {
      // multiply
      if (C_.e10 != 0) {
        // C <> 1
        D = ufpcreal::diy_fp_multiply(D, C_.c_, true);
      }
      // calculate round increment
      if ((D.f & C_DIY_ROUND_MASK) == C_DIY_ROUND_BIT) {
        // round to even and already even
        b = 0;
      } else {
        b = (int)((D.f & C_DIY_ROUND_BIT) != 0);
      }
      // shift and round
      D.f = rt::shr64(D.f, C_DIY_SHR_TO_FLT) + b;
      // handle round overflow
      if ((D.f & 9007199254740992LL) != 0) {
        D.f = rt::shr64(D.f, 1);
        ++D.e;
      }
      // calculate exponent
      D.e = D.e + C_DIY_EXP_TO_FLT;
      if (D.e >= C_EXP2_SPECIAL) {
        // /////////////////
        // overflow
        // /////////////////
        overflow = 1;
      } else if (D.e < -52) {
        // /////////////////
        // underflow
        // /////////////////
        overflow = -1;
      } else if (D.e <= 0) {
        // /////////////////
        // denormal (and also an extreme case of "D.e=-C_FRAC2_BITS", where
        // rounding may produce either the lowest denormal or underflow)
        // /////////////////
        n = 1 - D.e;
        // SHR amount
        // round bit
        bit_round = rt::shl64(1, n - 1);
        // mask for ulp and all least bits including the round one
        bit_round_mask = rt::shl64(bit_round, 2) - 1;
        // Note[floatx80]: works correctly despite the overflow is ignored in extreme case "D.e=-C_FRAC2_BITS"
        // round increment
        if ((D.f & bit_round_mask) == bit_round) {
          // round to even and already even -> no round-up
          b = 0;
        } else {
          b = (int)((D.f & bit_round) != 0);
        }
        // shift and round
        if (D.e == -52) {
          // extreme case: rounding may result in either lowest denormal or zero
          D.f = b;
          if (b == 0) {
            overflow = -1;
          }
        } else {
          D.f = rt::shr64(D.f, n) + b;
        }
        D.e = 0;
      } else {
        // /////////////////
        // normal: 0 < D.e < C_EXP2_SPECIAL
        // /////////////////
        // clear the implicit integer bit
        D.f = D.f & C_FLT_FRAC_MASK;
      }
    }
    // final result
    if (overflow < 0) {
      // underflow [+0|-0]
      pack_float(val_real_r, minus, 0, 0);
    } else if (overflow > 0) {
      // overflow [+Inf|-Inf]
      pack_float(val_real_r, minus, C_EXP2_SPECIAL, C_FLT_MANT_INF);
    } else {
      // no error
      pack_float(val_real_r, minus, D.e, D.f);
    }
    err_pos = 0;
    return val_real_r;
  }
};
double val_real(const rt::PStr<255>& src, i64& err_pos) {
  val_real_F f_{src, err_pos};
  return f_.run();
}

void StrReal(i32 len, i32 f, double d, Bool single_, rt::PStr<255>& s) {
  if (single_) {
    ufpcreal::str_real(len, f, d, ufpcreal::RT_S32REAL, s);
  } else {
    ufpcreal::str_real(len, f, d, ufpcreal::RT_S64REAL, s);
  }
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(pc);
}
}}
