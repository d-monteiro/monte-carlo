# Monte Carlo π (Qt, no QtCharts)

A tiny Qt/Widgets demo that estimates π by sampling random points in the unit square and counting how many fall inside the circle. The image updates as each point is drawn.

![alt text](image.png)

## Method

- Sample (x, y) ~ Uniform([0,1] × [0,1]).
- Inside test: (x − 0.5)² + (y − 0.5)² ≤ (0.5)².
- Let `inside` be the count of points inside after N samples.

Formulas:
- Area fraction: p̂ = inside / N ≈ area(circle) / area(square) = (π r²) / 1 = π/4 with r = 0.5.
- π estimate: π̂ = 4 · p̂ = 4 · inside / N.
- Standard error (approx.): SE(π̂) ≈ 4 · sqrt(p̂ (1 − p̂) / N).

## Build and run (Ubuntu/Debian)

- Build:
  - `qmake montecarlo.pro`
  - `make`
- Run:
  - `./montecarlo`
