
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2093.29 | 0.427416 | 7346.6ms | 631514 | 30 | 4.53661e+07 | 287709 | 1.03625 | 1.18257 | 1(Win) | true |
| simdjson (reflection) | 2067.77 | 0.110476 | 7459.25ms | 631514 | 640 | 6.62632e+07 | 291259 | 0.118533 | 1.19715 | 2(Loss) | true |
| Jsonifier (two-stage) | 1823.14 | 0.143819 | 8329.81ms | 631514 | 320 | 7.22284e+07 | 330341 | 0.480634 | 1.35782 | 3(Loss) | true |
| Glaze | 1724.87 | 0.0893417 | 9041.45ms | 631514 | 640 | 6.22787e+07 | 349161 | 0.273997 | 1.43519 | 4(Loss) | true |
| simdjson (ondemand) | 1293.88 | 0.192506 | 5996.34ms | 631514 | 640 | 5.13857e+08 | 465466 | 0.188176 | 1.91329 | 5(Loss) | true |
