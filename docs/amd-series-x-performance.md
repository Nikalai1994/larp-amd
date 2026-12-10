# AMD Radeon / Series X — performance validation

This branch changes XeSS input collection and F9 reporting, not the game's
renderer or synchronization contracts. Actual frame pacing and FPS require
measurement on the target Radeon and driver.

## Controlled A/B test

Use the same resolution, output mode, Series X profile, upscaler and quality.
Keep the existing shader cache; allow shader compilation to complete.
Measure the same 60–120 second route at least three times per configuration.
Record driver/GPU, VRAM budget/use, base FPS, F9 shown FPS, 1% low, 0.1% low
and longest frame time. Compare FG off, XeSS 2x and FSR 2x separately.
The F9 XeSS shown rate uses SDK-reported additional pictures over its sample
window; it is not a measurement of monitor scanout. The AMD proxy rate is
still an estimate.

## Existing controls to test individually

- Start with the stock pacing defaults. Try LARP_EVEN_PACING=1 only as a
  separate experiment; it is not enabled by this branch.
- If new pipeline creation causes hitches, try Pipeline wait = 8 ms.
  Check for missing geometry or effects; this setting can skip a draw.
- If FSR proxy pacing flickers or stutters, use larp pacing instead.
- Do not combine driver-global Anti-Lag and XeSS latency pacing blindly.
- Avoid increasing shader worker counts or changing GPU fences without
  measured evidence. Keep crash guards and cache behavior intact.

Collect the launcher's Zip logs for a report after each problematic run.
XeSS logs include missed inputs, pauses, long presents and XeLL wait duration.
For a short separate diagnostic run LARP_CARD_TIMES=1 adds timing detail;
turn it off for performance comparisons because instrumentation has overhead.

## Interpretation

Generation increases displayed pictures, not simulation or input sampling rate.
If the base rate falls substantially with FG on, compare perceived smoothness
and latency rather than the output FPS alone. At a VRAM limit, reducing internal
render resolution or texture detail may be more effective than frame generation.
No FPS improvement is claimed until the A/B comparison is complete.
