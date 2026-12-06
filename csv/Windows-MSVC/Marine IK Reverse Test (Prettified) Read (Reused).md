
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2093.26 | 0.258385 | 5596.8ms | 7351818 | 80 | 5.99196e+09 | 3.34944e+06 | 2.23563 | 1.18274 | 1(Win) | true |
| Jsonifier | 2050.13 | 0.534986 | 5744.3ms | 7351818 | 40 | 1.33898e+10 | 3.41991e+06 | 0.16316 | 1.20764 | 2(Loss) | true |
| Glaze | 701.189 | 0.837192 | 7330.77ms | 7351818 | 40 | 2.80304e+11 | 9.99907e+06 | 0.0545836 | 3.53088 | 3(Loss) | true |
| simdjson (ondemand) | 459.7 | 0.965488 | 11005.1ms | 7351818 | 30 | 6.50511e+11 | 1.52518e+07 | 1.73987 | 5.38571 | 4(Loss) | true |
