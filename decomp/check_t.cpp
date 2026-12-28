template<int T> struct S { int f() { return T; } };
template struct S<0>;
template struct S<1>;
template struct S<2>;
template struct S<10>;
template<int T, int U> struct P { int f() { return T+U; } };
template struct P<0,64>;
