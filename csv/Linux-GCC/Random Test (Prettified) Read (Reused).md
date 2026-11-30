
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2337.58 | 0.0590917 | 9418.9ms | 728486 | 1280 | 3.94796e+07 | 297204 | 0.0499681 | 1.05901 | 1(Win) | true |
| simdjson (reflection) | 2159.39 | 0.256064 | 9942.82ms | 728486 | 30 | 2.03611e+07 | 321730 | 0.353495 | 1.14639 | 2(Loss) | true |
| Jsonifier (two-stage) | 2125.38 | 0.688774 | 5071.33ms | 728486 | 30 | 1.52071e+08 | 326878 | 0.540435 | 1.16475 | 3(Loss) | true |
| simdjson (ondemand) | 1930.49 | 0.432487 | 5219.8ms | 728486 | 40 | 9.68975e+07 | 359876 | 0.255003 | 1.28234 | 4(Loss) | true |
| Glaze | 1514.05 | 0.125424 | 6806.36ms | 728486 | 160 | 5.29959e+07 | 458861 | 0.7644 | 1.63509 | 5(Loss) | true |
