# Hardware acceptance plan — V1 and V3/K1

**No tests have been executed on physical devices yet.** The preparatory V1 and V3 builds and software checks passed. No device performance or transmission inhibition has been verified on hardware. Do not flash a mismatched hardware revision. This plan is not a release approval.

## Test on each hardware revision independently

First connect the radio RF port to a suitable 50-ohm dummy load and power measurement equipment. Verify that the firmware does not transmit on the tested paths, including outside ARDF mode, before performing antenna or over-the-air receive tests.

| Test | Expected behaviour | V1 | V3/K1 |
| --- | --- | --- | --- |
| Startup / correct hardware | boots without speech, normal display | Pending | Pending |
| Idle PTT outside DF | no RF output | Pending | Pending |
| Menu navigation | understandable generated Morse, stable display | Pending | Pending |
| Menu exit and interrupted announcement | no stuck tone; receiver audio returns | Pending | Pending |
| Morse speed | correct speed, value persists after reboot | Pending | Pending |
| DF / ARDF mode | correct display, no spoken feedback | Pending | Pending |
| Brief PTT in DF | signal-strength snapshot, never RF TX | Pending | Pending |
| Hold PTT / release | compass tone while held, stops on release, never RF TX | Pending | Pending |
| Gain / attenuation | expected audible feedback, manageable strong-signal range | Pending | Pending |
| Frequency or status readback (EXIT) | appropriate Morse for the supported mode | Pending | Pending |
| Frequency entry | selected frequency agrees with display and receiver | Pending | Pending |
| Weak and strong receive signal | tone or snapshot changes appropriately | Pending | Pending |
| Power cycle | Morse and ARDF settings persist; no old speech menu | Pending | Pending |
| RX audio restoration | normal received audio after ending tones | Pending | Pending |
| Other RF-key / accessory paths | no unexpected transmission; no reg-write shortcuts | Pending | Pending |

Record radio model/revision, firmware hash, test date, measured observation and any discrepancy. Differences between generations are expected; do not assume the V1 and V3 key sequences are identical. The V1 source uses short EXIT for status in simple DF and long EXIT for frequency; V3 uses short EXIT for frequency when no number entry is active. The power and RF tests must not be treated as passed until actually measured.
