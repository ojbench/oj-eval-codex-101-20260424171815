#include <bits/stdc++.h>
using namespace std;

/*
Problem:
  Custom clock where:
   - 1 minute = a seconds
   - 1 hour = b minutes
   - 1 day = c hours (hour hand makes exactly one full turn per day)
  Current time is f hours, e minutes, d seconds (0-based within ranges).

Definition of "hands coincide" (per update): the three integer readouts are equal:
  hour == minute == second, under their respective modular bases.

We need the smallest s >= 0 such that after s seconds added, the three integer
values (hour, minute, second) are equal.

Let bases be:
  S = a            (seconds per minute)
  M = b            (minutes per hour)
  H = c            (hours per day)

State after s seconds:
  second = (d + s) mod S
  minute = (e + floor((d + s) / S)) mod M
  hour   = (f + floor((e + floor((d + s)/S)) / M)) mod H

We need second == minute == hour.

We can brute-force s from 0 up to L-1 where L is the full cycle length in seconds:
   L = S * M * H (one full day in seconds)
Constraints: a,b,c <= 1e3, so L <= 1e9.
This is too large for linear scan, but we can reason with congruences.

Observation:
 If second == minute == x, then (d + s) mod S = x and (e + floor((d + s)/S)) mod M = x.
 Let q = floor((d + s)/S), r = (d + s) mod S = x.
 Then s = q*S + r - d with 0 <= r < S and r = x.
 The minute condition becomes (e + q) mod M = x.
 The hour condition becomes (f + floor((e + q)/M)) mod H = x.

Let t = q (number of minute ticks advanced). For each x in [0,S-1], we need:
  (e + t) mod M = x  --> t ≡ x - e (mod M)
  Let k = floor((e + t)/M). Then hour: (f + k) mod H = x.

Write t = e + m - x where m is a multiple of M: t = (x - e) + m, with m ≡ 0 (mod M).
Then k = floor((e + t)/M) = floor((e + (x - e + m))/M) = floor((x + m)/M) = floor(x/M) + m/M = 0 + m/M since 0<=x<M.
Thus k = m / M and is an integer.

Hour condition: (f + m/M) mod H = x.
Let y = m/M (an integer). Then the conditions reduce to:
  - y is any integer >= ? (nonnegativity not strictly required due to modulo wrap)
  - x in [0, min(S-1, M-1)] because minute==x implies x<M; also second==x implies x<S.
  - (f + y) mod H = x.

So for each x in [0, min(S, M) - 1], choose y such that (f + y) mod H = x.
Let y = (x - f) mod H + tH, for any integer t.

Now t = q = number of minute ticks = e + t' where t'?
We had t = q = (x - e) + m with m = y*M.
Therefore q = (x - e) + y*M.

We also need s = q*S + x - d >= 0 and minimal nonnegative.
Given x and y that satisfy above, define q as above, then compute s. The minimal s >= 0 is achieved by choosing the minimal y of the form y0 = (x - f) mod H (taken as nonnegative representative in [0, H-1]) and then, if needed, increase by multiples of H to make s >= 0 minimal.

We can thus iterate x in [0, min(S, M)-1], and for each, compute the minimal s >= 0 among y = y0 + t*H (t integer >= 0 potentially negative) that minimizes s = ((x - e) + (y0 + t*H)*M)*S + x - d, subject to s >= 0.
Since s is affine in t with slope (H*M*S) > 0, the minimal s >= 0 occurs for the smallest t such that s >= 0. That t can be computed by ceiling division.

Finally take the minimal s across x.

This runs in O(min(S, M)) time which is <= 1e3.
*/

static inline long long ceil_div(long long a, long long b) {
    // ceil(a / b) for integers, b > 0
    if (b <= 0) return 0; // not expected
    if (a >= 0) return (a + b - 1) / b;
    else return a / b; // in C++ round toward zero; for negative a, a/b is floor toward zero; we need ceil
}

static inline long long ceil_div_int(long long a, long long b) {
    // correct ceil for possibly negative a, b>0
    if (b <= 0) return 0;
    if (a >= 0) return (a + b - 1) / b;
    else return a / b; // will adjust below
}

long long ceil_div_correct(long long a, long long b) {
    // Assumes b > 0
    if (a >= 0) return (a + b - 1) / b;
    // For negative a: ceil(a/b) = - floor((-a)/b)
    return - ((-a) / b) ;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a,b,c,d,e,f;
    if(!(cin>>a>>b>>c>>d>>e>>f)){
        return 0;
    }

    long long S=a, M=b, H=c;

    long long ans = -1;
    long long upperX = min({S, M, H}) - 1; // x must be valid for second, minute, and hour displays
    for(long long x=0; x<=upperX; ++x){
        long long y0 = (x - f) % H;
        if(y0 < 0) y0 += H;
        // s(t) = ((x - e) + (y0 + t*H)*M)*S + x - d
        long long base = ((x - e) + y0*M);
        long long slope = H*M; // multiplier for t before *S
        long long const_term = x - d;
        // Need s = (base + slope*t)*S + const_term >= 0
        // Equivalent: base + slope*t >= ceil_div(-const_term, S)
        long long rhs;
        // compute ceil((-const_term)/S)
        long long negc = -const_term;
        if (negc >= 0) rhs = (negc + S - 1) / S; else rhs = - ((-negc) / S); // ceil for integer division
        long long t_min;
        if (slope > 0) {
            long long need = rhs - base; // need <= slope*t
            if (need <= 0) t_min = 0;
            else t_min = (need + slope - 1) / slope; // ceil(need/slope)
        } else {
            t_min = 0; // shouldn't happen
        }

        long long q = (x - e) + (y0 + t_min*H)*M;
        long long s = q*S + x - d;
        if (s < 0) continue; // safety
        if (ans == -1 || s < ans) ans = s;
    }

    // As a fallback (should not happen), if ans stays -1, it means x loop empty or arithmetic issue.
    if (ans < 0) ans = 0;
    cout << ans << '\n';
    return 0;
}
