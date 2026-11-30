
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3029.54 | 0.174053 | 781.362ms | 1691 | 80 | 68.6733 | 532.312 | 0.0774321 | 1.82719 | 6.01064 | 1.00296 | 0.000591366 | 9.6097e-05 | 0 | 1(Win) | true |
| Glaze | 2487.78 | 0.237573 | 790.439ms | 1691 | 30 | 71.1506 | 648.233 | 0.0308436 | 2.19604 | 8.57363 | 1.60201 | 0.00118273 | 0.000157698 | 9.8561e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2079.67 | 0.0878706 | 808.185ms | 1691 | 160 | 74.2861 | 775.444 | 0.744596 | 2.56062 | 8.95387 | 1.33412 | 0.000591366 | 0.000129361 | 7.39208e-06 | 3(Loss) | true |
| simdjson (reflection) | 2011.55 | 0.175281 | 808.165ms | 1691 | 1280 | 2527.58 | 801.701 | 0.629143 | 2.67517 | 8.92726 | 1.38675 | 0.00178195 | 0.000326637 | 0.00023516 | 4(Loss) | true |
| simdjson (ondemand) | 1814.71 | 0.121214 | 818.165ms | 1691 | 320 | 371.303 | 888.663 | 0.070281 | 2.93225 | 9.18332 | 1.35009 | 0.00156158 | 6.65287e-05 | 7.39208e-06 | 5(Loss) | true |
