// Sin, Cos, ArcTan, Exp and Ln of the Free Pascal 3.2.2 run time library for Win64 (rtl/inc/genmath.inc), in C++.
// The C library rounds a few results differently in the last bit, which moves single dots of circles by one.
// Free Pascal RTL: LGPL with static linking exception (licenses/COPYING.FPC.txt); genmath.inc in turn is based on Cephes
// (Stephen L. Moshier) and on fdlibm: Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved. Developed at SunPro,
// a Sun Microsystems, Inc. business. Permission to use, copy, modify, and distribute this software is freely granted,
// provided that this notice is preserved.
#include "rt.h"
#include <cmath>
#include <cstring>
namespace GodPlanet { namespace rt {
static i32 hi(double d) { u64 u; memcpy(&u, &d, 8); return (i32)(u >> 32); }
static u32 lo(double d) { u64 u; memcpy(&u, &d, 8); return (u32)u; }
static void sethi(double& d, i32 h) { u64 u; memcpy(&u, &d, 8); u = (u & 0xFFFFFFFFull) | ((u64)(u32)h << 32); memcpy(&d, &u, 8); }
static const double PIO4 = 7.85398163397448309616E-1, lossth = 1.073741824e9, two24 = 16777216.0, twon24 = 5.9604644775390625e-08;
static const double sincof[6] = {1.58962301576546568060E-10, -2.50507477628578072866E-8, 2.75573136213857245213E-6, -1.98412698295895385996E-4, 8.33333333332211858878E-3, -1.66666666666666307295E-1};
static const double coscof[6] = {-1.13585365213876817300E-11, 2.08757008419747316778E-9, -2.75573141792967388112E-7, 2.48015872888517045348E-5, -1.38888888888730564116E-3, 4.16666666666665929218E-2};
static double polevl(double x, const double* c, int n) { double a = c[0]; for (int i = 1; i <= n; i++) a = a * x + c[i]; return a; }
static double floord(double x) { double t = std::trunc(x); return x >= 0.0 || x == t ? t : t - 1.0; }
static const double PIo2[8] = {1.57079625129699707031e+00, 7.54978941586159635335e-08, 5.39030252995776476554e-15, 3.28200341580791294123e-22, 1.27065575308067607349e-29, 1.22933308981111328932e-36, 2.73370053816464559624e-44, 2.16741683877804819444e-51};
static const i32 ipio2[66] = {0xA2F983, 0x6E4E44, 0x1529FC, 0x2757D1, 0xF534DD, 0xC0DB62, 0x95993C, 0x439041, 0xFE5163, 0xABDEBB, 0xC561B7, 0x246E3A, 0x424DD2, 0xE00649, 0x2EEA09, 0xD1921C, 0xFE1DEB, 0x1CB129, 0xA73EE8, 0x8235F5, 0x2EBB44, 0x84E99C, 0x7026B4, 0x5F7E41, 0x3991D6, 0x398353, 0x39F49C, 0x845F8B, 0xBDF928, 0x3B1FF8, 0x97FFDE, 0x05980F, 0xEF2F11, 0x8B5A0A, 0x6D1F6D, 0x367ECF, 0x27CB09, 0xB74F46, 0x3F669E, 0x5FEA2D, 0x7527BA, 0xC7EBE5, 0xF17B3D, 0x0739F7, 0x8A5292, 0xEA6BFB, 0x5FB11F, 0x8D5D08, 0x560330, 0x46FC7B, 0x6BABF0, 0xCFBC20, 0x9AF436, 0x1DA9E3, 0x91615E, 0xE61B08, 0x659985, 0x5F14A0, 0x68408D, 0xFFD880, 0x4D7327, 0x310606, 0x1556CA, 0x73A8C9, 0x60E27B, 0xC08C6B};
static int k_rem_pio2(const double* x, double* y, i32 e0, i32 nx) {   // prec = 2
  i32 i, ih, j, jz, jx, jv, jp, jk, carry, k, n, q0, t, iq[20]; double f[20], fq[20], q[20], z, fw;
  jk = 4; jp = jk; jx = nx - 1; jv = (e0 - 3) / 24; if (jv < 0) jv = 0; q0 = e0 - 24 * (jv + 1); j = jv - jx;
  for (i = 0; i <= jx + jk; i++, j++) f[i] = j < 0 ? 0.0 : ipio2[j];
  for (i = 0; i <= jk; i++) { fw = 0.0; for (j = 0; j <= jx; j++) fw = fw + x[j] * f[jx + i - j]; q[i] = fw; }
  jz = jk;
  for (;;) {
    i = 0; z = q[jz];
    for (j = jz; j >= 1; j--) { fw = std::trunc(twon24 * z); iq[i] = (i32)(i64)(z - two24 * fw); z = q[j - 1] + fw; i++; }
    z = std::ldexp(z, q0); z = z - 8.0 * floord(z * 0.125); n = (i32)(i64)z; z = z - n; ih = 0;
    if (q0 > 0) { t = (i32)((u32)iq[jz - 1] >> (24 - q0)); n += t; iq[jz - 1] -= t << (24 - q0); ih = (i32)((u32)iq[jz - 1] >> (23 - q0)); }
    else if (q0 == 0) ih = (i32)((u32)iq[jz - 1] >> 23);
    else if (z >= 0.5) ih = 2;
    if (ih > 0) {
      n++; carry = 0;
      for (i = 0; i <= jz - 1; i++) { t = iq[i]; if (carry == 0) { if (t != 0) { carry = 1; iq[i] = 0x1000000 - t; } } else iq[i] = 0xffffff - t; }
      if (q0 == 1) iq[jz - 1] &= 0x7fffff; else if (q0 == 2) iq[jz - 1] &= 0x3fffff;
      if (ih == 2) { z = 1.0 - z; if (carry != 0) z = z - std::ldexp(1.0, q0); }
    }
    if (z != 0.0) break;
    t = 0; for (i = jz - 1; i >= jk; i--) t |= iq[i];
    if (t != 0) break;
    k = 1; while (iq[jk - k] == 0) k++;
    for (i = jz + 1; i <= jz + k; i++) { f[jx + i] = ipio2[jv + i]; fw = 0.0; for (j = 0; j <= jx; j++) fw = fw + x[j] * f[jx + i - j]; q[i] = fw; }
    jz += k;
  }
  if (z == 0.0) { do { jz--; q0 -= 24; } while (iq[jz] == 0); }
  else {
    z = std::ldexp(z, -q0);
    if (z >= two24) { fw = std::trunc(twon24 * z); iq[jz] = (i32)(i64)(z - two24 * fw); jz++; q0 += 24; iq[jz] = (i32)(i64)fw; } else iq[jz] = (i32)(i64)z;
  }
  fw = std::ldexp(1.0, q0); for (i = jz; i >= 0; i--) { q[i] = fw * iq[i]; fw = fw * twon24; }
  for (i = jz; i >= 0; i--) { fw = 0.0; for (k = 0; k <= jp && k <= jz - i; k++) fw = fw + PIo2[k] * q[i + k]; fq[jz - i] = fw; }
  fw = 0.0; for (i = jz; i >= 0; i--) fw = fw + fq[i];
  y[0] = ih == 0 ? fw : -fw; fw = fq[0] - fw; for (i = 1; i <= jz; i++) fw = fw + fq[i]; y[1] = ih == 0 ? fw : -fw;
  return n & 7;
}
static int rem_pio2(double x, double& z) {
  double y = std::fabs(x), tx[3], ty[3]; int r = 0;
  if (y < PIO4) { z = x; return 0; }
  if (y < lossth) {
    y = floord(x / PIO4); i32 i = (i32)(i64)(y - 16.0 * floord(y * 0.0625)); if (i & 1) { i++; y = y + 1.0; }
    z = ((x - y * 7.85398125648498535156E-1) - y * 3.77489470793079817668E-8) - y * 2.69515142907905952645E-15; r = (i32)((u32)i >> 1) & 7;
    if (std::fabs(z) > 2.384185791015625E-7) return r;
  }
  z = std::fabs(x); i32 e0 = (hi(z) >> 20) - 1046; if (e0 == 0x7ff - 1046) { z = x - x; return 0; }
  sethi(z, hi(z) - (e0 << 20)); tx[0] = std::trunc(z); z = (z - tx[0]) * two24; tx[1] = std::trunc(z); tx[2] = (z - tx[1]) * two24; int nx = 3; while (tx[nx - 1] == 0.0) nx--;
  r = k_rem_pio2(tx, ty, e0, nx);
  if (x < 0) { r = (-r) & 7; z = -ty[0] - ty[1]; } else z = ty[0] + ty[1];
  return r;
}
double sin_(double d) {
  if (d == 0.0) return d;
  double z; int j = rem_pio2(d, z) & 3; double zz = z * z;
  double y = (j == 1 || j == 3) ? 1.0 - std::ldexp(zz, -1) + zz * zz * polevl(zz, coscof, 5) : z + z * z * z * polevl(zz, sincof, 5);
  return j > 1 ? -y : y;
}
double cos_(double d) {
  double z; int j = rem_pio2(d, z) & 3; double zz = z * z;
  double y = (j == 1 || j == 3) ? z + z * z * z * polevl(zz, sincof, 5) : 1.0 - std::ldexp(zz, -1) + zz * zz * polevl(zz, coscof, 5);
  return j == 1 || j == 2 ? -y : y;
}
double atan_(double d) {
  static const double ah[4] = {4.63647609000806093515e-01, 7.85398163397448278999e-01, 9.82793723247329054082e-01, 1.57079632679489655800e+00};
  static const double al[4] = {2.26987774529616870924e-17, 3.06161699786838301793e-17, 1.39033110312309984516e-17, 6.12323399573676603587e-17};
  static const double T[11] = {3.33333333333329318027e-01, -1.99999999998764832476e-01, 1.42857142725034663711e-01, -1.11111104054623557880e-01, 9.09088713343650656196e-02, -7.69187620504482999495e-02, 6.66107313738753120669e-02, -5.83357013379057348645e-02, 4.97687799461593236017e-02, -3.65315727442169155270e-02, 1.62858201153657823623e-02};
  i32 hx = hi(d), ix = hx & 0x7fffffff, id;
  if (ix >= 0x44100000) { if (ix > 0x7ff00000 || (ix == 0x7ff00000 && lo(d) != 0)) return d + d; return hx > 0 ? ah[3] + al[3] : -ah[3] - al[3]; }
  if (ix < 0x3fdc0000) { if (ix < 0x3e200000) return d; id = -1; }
  else {
    d = std::fabs(d);
    if (ix < 0x3ff30000) { if (ix < 0x3fe60000) { id = 0; d = (2.0 * d - 1.0) / (2.0 + d); } else { id = 1; d = (d - 1.0) / (d + 1.0); } }
    else if (ix < 0x40038000) { id = 2; d = (d - 1.5) / (1.0 + 1.5 * d); }
    else { id = 3; d = -1.0 / d; }
  }
  double z = d * d, w = z * z, s1 = z * (T[0] + w * (T[2] + w * (T[4] + w * (T[6] + w * (T[8] + w * T[10]))))), s2 = w * (T[1] + w * (T[3] + w * (T[5] + w * (T[7] + w * T[9]))));
  if (id < 0) return d - d * (s1 + s2);
  z = ah[id] - ((d * (s1 + s2) - al[id]) - d); return hx < 0 ? -z : z;
}
double exp_(double d) {
  static const double L2H = 6.93147180369123816490e-01, L2L = 1.90821492927058770002e-10;
  double h = 0, l = 0, t; i32 k = 0; u32 hx = (u32)hi(d), xsb = hx >> 31; hx &= 0x7fffffff;
  if (hx >= 0x40862E42) { if (hx >= 0x7ff00000) { if ((hx & 0xfffff) | lo(d)) return d + d; return xsb ? 0.0 : d; } if (d > 7.09782712893383973096e+02) return HUGE_VAL; if (d < -7.45133219101941108420e+02) return 0.0; }
  if (hx > 0x3fd62e42) {
    if (hx < 0x3FF0A2B2) { h = xsb ? d + L2H : d - L2H; l = xsb ? -L2L : L2L; k = 1 - (i32)xsb - (i32)xsb; }
    else { k = (i32)(i64)(1.44269504088896338700e+00 * d + (xsb ? -0.5 : 0.5)); t = k; h = d - t * L2H; l = t * L2L; }
    d = h - l;
  } else if (hx < 0x3e300000) return 1.0 + d;
  t = d * d; double c = d - t * (1.66666666666666019037e-01 + t * (-2.77777777770155933842e-03 + t * (6.61375632143793436117e-05 + t * (-1.65339022054652515390e-06 + t * 4.13813679705723846039e-08))));
  if (k == 0) return 1.0 - ((d * c) / (c - 2.0) - d);
  double y = 1.0 - ((l - (d * c) / (2.0 - c)) - h);
  if (k >= -1021) { sethi(y, (i32)((u32)hi(y) + ((u32)k << 20))); return y; }
  sethi(y, (i32)((u32)hi(y) + ((u32)(k + 1000) << 20))); return y * 9.33263618503218878990e-302;
}
double ln_(double d) {
  if (d <= 0) runerror(207);
  static const double L2H = 6.93147180369123816490e-01, L2L = 1.90821492927058770002e-10;
  i32 k = 0, hx = hi(d), i, j;
  if (hx < 0x00100000) { k -= 54; d = d * 1.80143985094819840000e+16; hx = hi(d); }
  if (hx >= 0x7ff00000) return d + d;
  k += (hx >> 20) - 1023; hx &= 0xfffff; i = (hx + 0x95f64) & 0x100000; sethi(d, hx | (i ^ 0x3ff00000)); k += i >> 20; double f = d - 1.0, dk = k, R;
  if ((0xfffff & (2 + hx)) < 3) {
    if (f == 0) return k == 0 ? 0.0 : dk * L2H + dk * L2L;
    R = f * f * (0.5 - 0.33333333333333333 * f); return k == 0 ? f - R : dk * L2H - ((R - dk * L2L) - f);
  }
  double s = f / (2.0 + f), z = s * s, w = z * z; i = hx - 0x6147a; j = 0x6b851 - hx;
  double t1 = w * (3.999999999940941908e-01 + w * (2.222219843214978396e-01 + w * 1.531383769920937332e-01)), t2 = z * (6.666666666666735130e-01 + w * (2.857142874366239149e-01 + w * (1.818357216161805012e-01 + w * 1.479819860511658591e-01)));
  i |= j; R = t2 + t1;
  if (i > 0) { double q = 0.5 * f * f; return k == 0 ? f - (q - s * (q + R)) : dk * L2H - ((q - (s * (q + R) + dk * L2L)) - f); }
  return k == 0 ? f - s * (f - R) : dk * L2H - ((s * (f - R) - dk * L2L) - f);
}
} }
