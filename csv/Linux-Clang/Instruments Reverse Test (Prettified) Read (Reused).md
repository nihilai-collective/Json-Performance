
----
### Instruments Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1032.01 | 0.0292647 | 9130.22ms | 183677 | 1280 | 3.15818e+06 | 169734 | 0.0212824 | 4.92095 | 22.5099 | 4.49471 | 0.00497215 | 2.59287e-05 | 1.70518e-05 | 1(Win) | true |
| simdjson (ondemand) | 430.293 | 0.265308 | 5300.82ms | 183677 | 30 | 3.49948e+07 | 407090 | 0.177304 | 11.8408 | 58.181 | 10.4225 | 0.0352396 | 3.17586e-05 | 2.66773e-05 | 2(Loss) | true |
