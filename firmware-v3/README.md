# V3 / K1 Morse-only ARDF development firmware

Supported hardware: UV-K5 V3 and UV-K1 with PY32F071. Not compatible with V1.

Build from this directory using Arm GNU Toolchain 13.3.Rel1:

```sh
cmake --preset ARDF-Morse
cmake --build --preset ARDF-Morse
```

This experimental source-only edition uses generated Morse and signal tones only. It is not yet a release or hardware-validated receiver. Do not flash a binary until the appropriate hardware generation and test plan have been confirmed.

Upstream ARDF firmware: [Dennis Real (DL9CAT)](https://github.com/reald/uv-k1-k5v3-firmware-custom), based on the F4HWN firmware [armel/uv-k1-k5v3-firmware-custom](https://github.com/armel/uv-k1-k5v3-firmware-custom) and earlier Quansheng community firmware. Copyright and license notices in the source files and vendor components remain applicable. See the [project README](../README.md) for contributor acknowledgements and third-party notices.

## Credits

Many thanks to various people:

* [Muzkr](https://github.com/muzkr)
* [Andrej](https://github.com/Tunas1337)
* [Egzumer](https://github.com/egzumer)
* [OneOfEleven](https://github.com/OneOfEleven)
* [DualTachyon](https://github.com/DualTachyon)
* [Mikhail](https://github.com/fagci)
* [Manuel](https://github.com/manujedi)
* @wagner
* @Lohtse Shar
* [@Matoz](https://github.com/spm81)
* @Davide
* @Ismo OH2FTG
* [OneOfEleven](https://github.com/OneOfEleven)
* @d1ced95
* and others I forget

## License

Copyright 2023 Dual Tachyon
https://github.com/DualTachyon

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
