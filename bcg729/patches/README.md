# Local patches to bcg729

Bundled bcg729 sources = upstream [bcg729](https://github.com/BelledonneCommunications/bcg729)
1.1.2 (commit fb19581, `src/` and `include/` only) + patches below, applied in order:

| Patch | Description | Upstream status |
|---|---|---|
| 0001 | Out-of-bounds read on too short bitstream / SID / RFC 3389 payload (CVE-2026-71980) | [issue #23](https://github.com/BelledonneCommunications/bcg729/issues/23), not fixed upstream |
| 0002 | Decoder: scale down excitation on LP synthesis overflow (as ITU code) | [PR #24](https://github.com/BelledonneCommunications/bcg729/pull/24), not merged |
| 0003 | Encoder: ITU taming procedure | [PR #24](https://github.com/BelledonneCommunications/bcg729/pull/24), not merged |
| 0004 | Decoder hardening: 64-bit accumulators in synthesis / post filter, division by 0 guard, output saturation | local only |
| 0005 | Encoder: 32-bit overflow fixes (pitch search, gain quantization, fixed codebook target, LSP quantizer), fixed gain kept in sync with decoder | local only |

Applying to fresh upstream sources (from bcg729 directory):
```
git am patches/*.patch
```
or
```
for p in patches/*.patch; do patch -p1 < $p; done
```

When updating bcg729, drop patches that are already included upstream.
