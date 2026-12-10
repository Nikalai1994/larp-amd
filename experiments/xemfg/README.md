# Experimental XeMFG host unlock (stock network)

Close the game. Back up bin/larp.exe. Copy BOTH larp.exe and
larp_xemfg_unlock.dll into bin (do not overwrite the original Intel SDK DLLs).
Select XeSS FG 2x in the existing launcher, Series X and an external upscaler.
Start the game, open F10 and try 3x, 4x, 5x, 6x. Check F9's reported output
rate and the log: only SDK-confirmed pictures count. Test 2x first.
To restore stock behavior, close the game and remove the bridge DLL.
Alternatively set LARP_XEMFG=0 in the process environment.

This integrates the upstream host_unlock fallback with the stock XeSS 2x
network, not the ported MFG network, standalone swap-chain takeover or custom
flip queue. It is not guaranteed to generate 6x on RX 6800 XT. It will reject
unrecognized SDK layouts and refuse the experimental XeSS path rather than
claiming success. Upstream tested SDK 3.0.2; the exact runtime pair is verified
by its layout checks. No Intel runtime binaries or model data are distributed.
The upstream MIT license is included. Source:
https://github.com/dashdogy/MFG-Unlocker/tree/753953773d4925bece82f92f191d0747b9973105/source/native/xess

CI checks compilation and logic, not real GPU generation. Record logs and
F9 screenshots for every multiplier. Keep the stable branch separate.

## Follow-up: smooth pacing and screen fill
F10: Smooth frame pacing is optional (default off). Try it at fixed 3x and compare base rate and frame intervals. XeSS receives a measured game-frame interval hint, not a generated-frame interval. F10: Fill entire screen removes host aspect bars by stretching; requires a restart and does not add field of view. Prefer the monitor's native resolution in F10 (restart) and borderless. Existing launcher environment overrides settings if present. GPU performance and visual quality still require testing on real hardware.

## Stability and image quality follow-up
Optional F10 XeSS stability guard: after 45 consecutive base-frame intervals of 42–100 ms, limits to 2x; after 180 consecutive 2–31 ms intervals restores requested multiplier. Resets interpolation history after >=100 ms gaps. This is a heuristic, not guaranteed GPU pacing, and output FPS can decrease. Optional automatic FSR sharpening uses existing FSR RCAS strength scaled from 0 to 0.3; manual nonzero strength overrides it. At 4K output and 19 base FPS / 100% GPU, test FSR Balanced or Performance and lower RT before increasing multiplier. No additional shader, no new neural model. Both options default off for regression comparison.

## Distance detail and stability follow-up
The existing experimental object distance, global/building/distant texture distance, and texture mip bias fields are moved to the main F10 page without duplicating field writes or changing defaults. Their in-game effect still needs validation. Try object distance 1.5 only if the current value is 1, then test texture distance independently; negative mip bias can introduce shimmer. Higher detail can increase VRAM use and lower base FPS. XeSS guard now accumulates pressure across mixed slow frames, ignores loading gaps >250 ms, and offers History only for fixed 3x–6x with stall history resets but no adaptive multiplier changes. No new output pacer or neural model is included.
