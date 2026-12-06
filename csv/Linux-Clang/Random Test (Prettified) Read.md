
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1850.28 | 0.0931727 | 9594.6ms | 728486 | 160 | 1.95824e+07 | 375477 | 0.0266665 | 1.33796 | 1(Win) | true |
| Jsonifier (two-stage) | 1840.23 | 0.0869669 | 9612.8ms | 728486 | 160 | 1.72475e+07 | 377528 | 0.014899 | 1.34527 | 2(Loss) | true |
| Glaze | 1376.64 | 0.186034 | 6374.87ms | 728486 | 40 | 3.52574e+07 | 504664 | 0.217992 | 1.79836 | 3(Loss) | true |
| simdjson (ondemand) | 1188.73 | 0.0683402 | 7454.7ms | 728486 | 80 | 1.2762e+07 | 584437 | 0.309305 | 2.08263 | 4(Loss) | true |
