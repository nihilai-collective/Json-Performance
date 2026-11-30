
----
### Random Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 22205.1 | 0.195181 | 43.071ms | 9255 | 80 | 48.1517 | 397.488 | 0.22278 | 0.103548 | 1(Win) | true |
| Glaze | 4055.56 | 0.200932 | 228.294ms | 9255 | 30 | 573.678 | 2176.33 | 0.00306335 | 0.603058 | 2(Loss) | true |
| simdjson (reflection) | 536.062 | 0.212278 | 1656.66ms | 9255 | 1280 | 1.56367e+06 | 16465 | 0.16749 | 4.61084 | 3(Loss) | true |
