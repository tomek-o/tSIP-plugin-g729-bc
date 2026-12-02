# Changelog

## [1.2] - 2026-12-01

### Changed
- Updated bundled bcg729 from 1.1.1 to 1.1.2 (upstream commit fb19581).
- Project is now built next to tSIP sources (../tSIP) instead of inside tSIP/baresip/modules;
  hardcoded post-build copy commands replaced with copy_to_tsip.bat.
- Local changes to bcg729 are kept as a patch series in `bcg729/patches` (see README there).

### Added
- Packet loss concealment: on lost packet(s) plugin generates audio using bcg729 frame erasure
  concealment (as many 10 ms frames as in last received packet) instead of leaving a gap.

### Fixed
- Heap buffer overflow in plugin decoder: received RTP payload larger than 720 bytes was decoded
  without checking output buffer capacity. Decoding is now limited to output buffer size,
  encoder checks output buffer size too. Removed `assert` on payload length not being multiple of 10
  (remote side could abort Debug build e.g. with G.729 Annex B SID frame).
- bcg729 decoder fixes, marked with "tSIP local fix" comments:
  - LP synthesis filter accumulates on 64 bits (32-bit accumulator could overflow),
  - post filter: tilt compensation correlations accumulated on 64 bits, guarded against division by 0
    (possible crash with wrapped 32-bit value), tilt filter and adaptive gain outputs are saturated
    instead of wrapping (full-scale samples flipping sign / clicks).
  Output is unchanged for streams that did not overflow before.
- bcg729 encoder: 32-bit overflows on loud input (local patch 0005): predicted fixed codebook gain was
  truncated to 16 bits making encoder and remote decoder diverge, pitch search correlations, fixed
  codebook target and LSP quantizer error sums could overflow. Bitstream is unchanged for input that
  did not overflow before.
- Memory leak when bcg729 encoder/decoder initialization failed.
- Possible division by 0 in bcg729 LP2LSP conversion (upstream fix).
- Out-of-bounds read in bcg729 decoder on too short bitstream / SID / RFC 3389 CN payload
  (CVE-2026-71980, [bcg729 issue #23](https://github.com/BelledonneCommunications/bcg729/issues/23)),
  local fix not yet available upstream: too short frames are treated as erased.
  The plugin itself was not affected (it always passes 10-byte active frames to the decoder).
- Loud, distorted / clipped audio on steady tones (e.g. 3 kHz tone, frequency sweep):
  applied both commits from unmerged [bcg729 PR #24](https://github.com/BelledonneCommunications/bcg729/pull/24)
  (18c9898, 9d13ae8) as a local patch:
  - decoder: on LP synthesis filter overflow scale down excitation and redo synthesis (as ITU reference code)
    instead of saturating output samples,
  - encoder: added ITU taming procedure limiting pitch gain on stationary signals, also protecting
    remote decoders. Bitstream is unchanged unless taming is triggered.

## [1.0] - 2022-12-06

### Added
- Initial release: G.729 codec plugin for tSIP softphone, based on bcg729 1.1.1.
