
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1919.9 | 0.0891187 | 1300.67ms | 11579 | 40 | 1050.95 | 5751.65 | 0.0298376 | 2.70261 | 12.546 | 2.43588 | 0.00224329 | 4.10225e-05 | 0 | 1(Win) | true |
| Jsonifier | 1884.32 | 0.0520914 | 1308.49ms | 11579 | 2560 | 23856.5 | 5860.27 | 0.0969524 | 2.73022 | 12.6199 | 2.66577 | 0.00216694 | 4.53407e-05 | 2.27041e-05 | 2(Loss) | true |
| simdjson (reflection) | 1796.05 | 0.0733094 | 1334.44ms | 11579 | 1280 | 26003.8 | 6148.28 | 0.0248098 | 2.84876 | 11.5171 | 2.00561 | 0.00379951 | 2.6921e-05 | 7.69173e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1621.81 | 0.0618487 | 1406.44ms | 11579 | 1280 | 22699.3 | 6808.81 | 0.0231142 | 3.18342 | 12.8119 | 2.34234 | 0.0030522 | 0.000123675 | 7.26666e-05 | 4(Loss) | true |
| Glaze | 1431.01 | 0.155905 | 1502.53ms | 11579 | 160 | 23157.6 | 7716.64 | 0.0254385 | 3.61261 | 15.2042 | 2.82322 | 0.00606648 | 6.20736e-05 | 3.45453e-05 | 5(Loss) | true |
