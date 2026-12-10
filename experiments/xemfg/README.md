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
