// RUN: %check_clang_tidy -std=c++20-or-later %s readability-implicit-bool-conversion %t
// RUN: %check_clang_tidy -std=c++20-or-later %s readability-implicit-bool-conversion %t \
// RUN: -config='{CheckOptions: \
// RUN:  {readability-implicit-bool-conversion.AllowIntegerConditions: true, \
// RUN:   readability-implicit-bool-conversion.AllowPointerConditions: true}}'

namespace std {
struct strong_ordering {
  int n;
  constexpr operator int() const { return n; }
  static const strong_ordering equal, greater, less;
};
constexpr strong_ordering strong_ordering::equal = {0};
constexpr strong_ordering strong_ordering::greater = {1};
constexpr strong_ordering strong_ordering::less = {-1};
} // namespace std

namespace PR93409 {
  struct X
  {
      auto operator<=>(const X&) const = default;
      bool m_b;
  };

  struct Y
  {
      auto operator<=>(const Y&) const = default;
      X m_x;
  };
  
  bool compare(const Y& y1, const Y& y2)
  {
     return y1 == y2 || y1 < y2 || y1 > y2;
  }
}

constexpr int implicitConversionIntOrPtrToBoolInIfConstevalIsNotIgnored(int i, void *p) {
  // There simply is no way to make the conversion a child of 'if consteval'
  // such that it reaches it only via the allowed intermediates (ParenExpr,
  // ExprWithCleanups, ...).
  if consteval {
    !i;
    // CHECK-MESSAGES: :[[@LINE-1]]:6: warning: implicit conversion 'int' -> 'bool'
  } else {
    !p;
    // CHECK-MESSAGES: :[[@LINE-1]]:6: warning: implicit conversion 'void *' -> 'bool'
  }

  return 0;
}
