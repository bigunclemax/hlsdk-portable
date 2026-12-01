#ifndef QNX_MATH_COMPAT_H
#define QNX_MATH_COMPAT_H

/*
 * QNX 6.5 + libstdc++ compatibility shims.
 *
 * The HLSdk build defines _NO_CPP_INLINES to avoid clashes between QNX's
 * C++ math.h overloads and libstdc++'s std::abs et al.  As a side effect
 * the float overloads of pow/fmod/atan2/sqrt/floor/ceil/round/trunc are
 * not declared, so libstdc++ selects its floating-point templates.  Those
 * templates promote float to float and call themselves recursively, which
 * GCC turns into a "b ." infinite loop.  At runtime any map or code path
 * reaching such a call (e.g. UTIL_AngleMod -> fmod(float,float)) hangs.
 *
 * Provide the missing float overloads in the global namespace.  <cmath>
 * imports them into std later through its "using ::fmod;" declarations,
 * so both qualified and unqualified calls work again.
 */

#if defined( __cplusplus ) && defined( _NO_CPP_INLINES ) && defined( __QNXNTO__ )

#include <math.h>

inline float pow( float x, float y )   { return powf( x, y ); }
inline float fmod( float x, float y )  { return fmodf( x, y ); }
inline float atan2( float y, float x ) { return atan2f( y, x ); }
inline float sqrt( float x )           { return sqrtf( x ); }
inline float floor( float x )          { return floorf( x ); }
inline float ceil( float x )           { return ceilf( x ); }
inline float round( float x )          { return roundf( x ); }
inline float trunc( float x )          { return truncf( x ); }

#endif // __cplusplus && _NO_CPP_INLINES && __QNXNTO__

#endif // QNX_MATH_COMPAT_H
