REM Historical LX1WJ/DO9RE ARDF project variant; differs from the upstream revision checked 2026-12-30. Prior notices and contributor credits retained.
@echo off
docker build -t uvk5 .
docker run --rm -v %CD%\compiled-firmware:/app/compiled-firmware uvk5 /bin/bash -c "cd /app && make clean && make && cp firmware* compiled-firmware/"
pause