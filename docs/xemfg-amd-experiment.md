# RX 6800 XT / experimental XeMFG investigation

This branch does NOT unlock 3x or 4x. It exposes the actual SDK limit in F10
and logs requested, supported and effective multipliers, without lying to
the SDK or replacing the stable 2x path.

Upstream reference: https://github.com/dashdogy/MFG-Unlocker/blob/main/docs/xemfg.md
License notice: https://github.com/dashdogy/MFG-Unlocker/blob/main/NOTICE.md

The upstream standalone path owns a DXGI swap chain and obtains depth,
motion vectors and camera inputs from supported upscaler hooks. Larp already
owns this integration and uses its own XeSS swap-chain API. Loading a second
standalone swap-chain owner is not an established compatible integration.

The upstream host path is a version-specific SDK unlock plus a model/pacing
integration. Intel-derived shader data is explicitly outside the upstream
MIT grant. Do not bundle that data or patched Intel binaries without checking
their terms. A simple change to Larp's supported_count cannot enable a missing
model and must not be used as an unlock.

Next integration gate: identify a compatible, documented host-facing API,
validate the exact locally installed XeFG and XeLL versions and capability
query, then test on physical RX 6800 XT at 2x/3x/4x using the same Series X
scene. Reject any runtime that fails initialization and preserve the stock
path. Existing LARP_XESS_PATH supports testing a user-provided compatible
SDK pair without overwriting the installed runtime. No external DLL is
downloaded or loaded automatically by this branch.
