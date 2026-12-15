---
title: Plane Geometry
summary: Cross products, orientation, polygons and the convex hull, all in integers.
---

Most contest geometry on integer points needs one tool: the **cross product**. It tells whether a turn goes left or right, whether segments cross, and how big a polygon is, using only multiplication and subtraction. Staying in integers (`long long`) avoids all rounding errors.

## How it works

For vectors $\vec{a} = (a_x, a_y)$ and $\vec{b} = (b_x, b_y)$, the cross product is $a_x b_y - a_y b_x$. For three points, $\mathrm{cross}(o, a, b)$ uses the vectors $a - o$ and $b - o$:
- positive: $b$ is to the **left** of the line $o \to a$ (a counterclockwise turn);
- negative: to the right;
- zero: the three points are on one line.

Its absolute value is twice the area of the triangle $o, a, b$.

```graph
node o@0,1 a@2,1 b@1,0 c@1,2
edge o>a
hl b
hl2 c
cap Going from $o$ to $a$, point $b$ is on the left ($\mathrm{cross} > 0$, green) and $c$ on the right ($\mathrm{cross} < 0$, red).
```

## Operations

### `cross(o, a, b)`
The orientation of the turn $o \to a \to b$. With coordinates up to $10^9$ the result fits in `long long`. **Complexity:** $O(1)$.

```cpp
using P = pair<long long, long long>;
auto cross = [](P o, P a, P b) {
    return (a.first - o.first) * (b.second - o.second) - (a.second - o.second) * (b.first - o.first);
};
cout << cross({0, 0}, {4, 0}, {1, 2}) << ' ' << cross({0, 0}, {4, 0}, {1, -2}) << ' ' << cross({0, 0}, {4, 0}, {8, 0}) << '\n';   // 8 -8 0
```

### `intersect(a, b, c, d)`
Segments $ab$ and $cd$ cross properly when $c$ and $d$ are on different sides of $ab$ **and** $a$ and $b$ on different sides of $cd$. Otherwise they can only touch, when an end point lies on the other segment (cross product $0$ and inside the bounding box). **Complexity:** $O(1)$.

```cpp
using P = pair<long long, long long>;
auto cross = [](P o, P a, P b) {
    return (a.first - o.first) * (b.second - o.second) - (a.second - o.second) * (b.first - o.first);
};
auto onSegment = [&](P a, P b, P p) {
    return cross(a, b, p) == 0 && min(a.first, b.first) <= p.first && p.first <= max(a.first, b.first) &&
           min(a.second, b.second) <= p.second && p.second <= max(a.second, b.second);
};
auto intersect = [&](P a, P b, P c, P d) {
    long long d1 = cross(a, b, c), d2 = cross(a, b, d), d3 = cross(c, d, a), d4 = cross(c, d, b);
    if (((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) && ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0))) return true;
    return onSegment(a, b, c) || onSegment(a, b, d) || onSegment(c, d, a) || onSegment(c, d, b);
};
cout << intersect({0, 0}, {4, 4}, {0, 4}, {4, 0}) << intersect({0, 0}, {2, 2}, {3, 3}, {5, 5})
     << intersect({0, 0}, {2, 2}, {2, 2}, {4, 0}) << '\n';   // 101
```

### `area(polygon)`
The **shoelace formula**: twice the area is $\left|\sum_i (x_i y_{i+1} - x_{i+1} y_i)\right|$, going around the polygon (the last point connects to the first). The sum is positive for counterclockwise order. **Complexity:** $O(n)$.

```cpp
vector<pair<long long, long long>> poly = {{0, 0}, {4, 0}, {4, 3}, {0, 3}};
long long twice = 0;
for (int i = 0; i < (int)poly.size(); i++) {
    auto [x1, y1] = poly[i];
    auto [x2, y2] = poly[(i + 1) % poly.size()];
    twice += x1 * y2 - x2 * y1;
}
cout << llabs(twice) << '\n';   // 24: the area is 12
```

### `pointInPolygon(p)`
Send a ray from $p$ to the right and count how many edges it crosses: odd means inside. First check whether $p$ lies on some edge (boundary). **Complexity:** $O(n)$.

### `convexHull(points)`
**Monotone chain**: sort the points by $x$ (then $y$). Build the lower hull from left to right, removing the last point while it makes a right turn; build the upper hull the same way from right to left. **Complexity:** $O(n \log n)$.

## Example: Point Location Test
**Problem.** For each test, given points $p_1, p_2, p_3$, tell whether $p_3$ is to the LEFT or RIGHT of the line going from $p_1$ to $p_2$, or on it (TOUCH).

**Idea.** The sign of $\mathrm{cross}(p_1, p_2, p_3)$ answers it directly.

```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long x1, y1, x2, y2, x3, y3;
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        long long c = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
        cout << (c > 0 ? "LEFT" : c < 0 ? "RIGHT" : "TOUCH") << '\n';
    }
}
```

## Example: Convex Hull
**Problem.** Given $n \le 2 \cdot 10^5$ distinct points, print every point that lies on the boundary of their convex hull, including points in the middle of hull edges.

**Idea.** Monotone chain, but pop only on a strict right turn ($\mathrm{cross} < 0$), so points on a straight edge stay. When all points are on one line, both halves contain every point, so merge the halves in a `set` to remove repeats.

```graph
node 21@0,4 25@0,0 33@1,2 43@2,2 44@2,1 63@4,2
edge 21-25 25-44 44-63 63-21
hl 21 25 44 63
cap The hull of the sample: $(2, 1)$, $(2, 5)$, $(4, 4)$ and $(6, 3)$; $(4, 4)$ lies in the middle of an edge but still counts. Nodes are named by their coordinates.
```

```cpp
#include <bits/stdc++.h>
using namespace std;

using P = pair<long long, long long>;

long long cross(P o, P a, P b) {
    return (a.first - o.first) * (b.second - o.second) - (a.second - o.second) * (b.first - o.first);
}

int main() {
    int n;
    scanf("%d", &n);
    vector<P> pts(n);
    for (auto& [x, y] : pts) scanf("%lld %lld", &x, &y);
    sort(pts.begin(), pts.end());
    vector<P> lower, upper;
    for (P p : pts) {
        while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower.back(), p) < 0) lower.pop_back();
        lower.push_back(p);
    }
    for (int i = n - 1; i >= 0; i--) {
        while (upper.size() >= 2 && cross(upper[upper.size() - 2], upper.back(), pts[i]) < 0) upper.pop_back();
        upper.push_back(pts[i]);
    }
    set<P> hull(lower.begin(), lower.end());
    hull.insert(upper.begin(), upper.end());
    printf("%d\n", (int)hull.size());
    for (auto [x, y] : hull) printf("%lld %lld\n", x, y);
}
```

## Common mistakes
- Using `double` where integers work: rounding makes "on the line" tests fail.
- `int` cross products: coordinates of $10^9$ give products near $4 \cdot 10^{18}$.
- Forgetting the touching cases (shared end points, collinear overlapping segments) in segment intersection.
- Convex hull with collinear points: decide whether they should be kept (`< 0`) or removed (`<= 0`).

## Problems
- [Point Location Test](https://cses.fi/problemset/task/2189) Easy
- [Line Segment Intersection](https://cses.fi/problemset/task/2190) Medium
- [Polygon Area](https://cses.fi/problemset/task/2191) Easy
- [Point in Polygon](https://cses.fi/problemset/task/2192) Medium
- [Polygon Lattice Points](https://cses.fi/problemset/task/2193) Medium
- [Convex Hull](https://cses.fi/problemset/task/2195) Medium
- [Convex Hull](https://open.kattis.com/problems/convexhull) Medium
