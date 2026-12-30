#!/bin/sh
# Historical LX1WJ/DO9RE ARDF project variant; differs from the upstream revision checked 2026-12-30. Prior notices and contributor credits retained.
docker --debug build -t uvk5 .
docker run --rm -v ${PWD}/compiled-firmware:/app/compiled-firmware uvk5 /bin/bash -c "cd /app && make clean && make -j 14 && cp firmware* compiled-firmware/"
