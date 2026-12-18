/*
 * Minimal column-major 4x4 matrix, replacing the fixed-function matrix stack
 * (glFrustum / gluLookAt / glTranslated / glRotated) that no longer exists in
 * core OpenGL, OpenGL ES or WebGL.
 */
#ifndef GUARD_MAT4_H
#define GUARD_MAT4_H

#include <cmath>

struct Mat4 {
	float m[16]; // column-major: element (row r, col c) is m[c * 4 + r]

	static Mat4 identity() {
		Mat4 r;
		for( int i = 0; i < 16; ++i ) r.m[i] = ( i % 5 == 0 ) ? 1.0f : 0.0f;
		return r;
	}

	// Same projection glFrustum() builds
	static Mat4 frustum( double l, double r, double b, double t, double n, double f ) {
		Mat4 o = identity();
		o.m[0]  = (float)( 2 * n / ( r - l ) );
		o.m[5]  = (float)( 2 * n / ( t - b ) );
		o.m[8]  = (float)( ( r + l ) / ( r - l ) );
		o.m[9]  = (float)( ( t + b ) / ( t - b ) );
		o.m[10] = (float)( -( f + n ) / ( f - n ) );
		o.m[11] = -1.0f;
		o.m[14] = (float)( -2 * f * n / ( f - n ) );
		o.m[15] = 0.0f;
		return o;
	}

	// Same view matrix gluLookAt() builds
	static Mat4 lookAt( double ex, double ey, double ez,
	                    double cx, double cy, double cz,
	                    double ux, double uy, double uz ) {
		double fx = cx - ex, fy = cy - ey, fz = cz - ez;
		double fl = std::sqrt( fx*fx + fy*fy + fz*fz );
		fx /= fl; fy /= fl; fz /= fl;
		// side = forward x up
		double sx = fy*uz - fz*uy, sy = fz*ux - fx*uz, sz = fx*uy - fy*ux;
		double sl = std::sqrt( sx*sx + sy*sy + sz*sz );
		sx /= sl; sy /= sl; sz /= sl;
		// true up = side x forward
		double tx = sy*fz - sz*fy, ty = sz*fx - sx*fz, tz = sx*fy - sy*fx;
		Mat4 o = identity();
		o.m[0] = (float)sx;  o.m[4] = (float)sy;  o.m[8]  = (float)sz;
		o.m[1] = (float)tx;  o.m[5] = (float)ty;  o.m[9]  = (float)tz;
		o.m[2] = (float)-fx; o.m[6] = (float)-fy; o.m[10] = (float)-fz;
		return o * translate( -ex, -ey, -ez );
	}

	static Mat4 translate( double x, double y, double z ) {
		Mat4 o = identity();
		o.m[12] = (float)x; o.m[13] = (float)y; o.m[14] = (float)z;
		return o;
	}

	// Rotation by angleDeg around the (not necessarily unit) axis, like glRotated()
	static Mat4 rotate( double angleDeg, double x, double y, double z ) {
		double len = std::sqrt( x*x + y*y + z*z );
		Mat4 o = identity();
		if( len == 0.0 ) return o;
		x /= len; y /= len; z /= len;
		double a = angleDeg * 3.14159265358979323846 / 180.0;
		double c = std::cos( a ), s = std::sin( a ), k = 1.0 - c;
		o.m[0] = (float)( x*x*k + c );   o.m[4] = (float)( x*y*k - z*s ); o.m[8]  = (float)( x*z*k + y*s );
		o.m[1] = (float)( y*x*k + z*s ); o.m[5] = (float)( y*y*k + c );   o.m[9]  = (float)( y*z*k - x*s );
		o.m[2] = (float)( x*z*k - y*s ); o.m[6] = (float)( y*z*k + x*s ); o.m[10] = (float)( z*z*k + c );
		return o;
	}

	Mat4 operator*( const Mat4& b ) const {
		Mat4 o;
		for( int c = 0; c < 4; ++c ) {
			for( int r = 0; r < 4; ++r ) {
				float sum = 0.0f;
				for( int k = 0; k < 4; ++k ) sum += m[k * 4 + r] * b.m[c * 4 + k];
				o.m[c * 4 + r] = sum;
			}
		}
		return o;
	}
};

#endif
