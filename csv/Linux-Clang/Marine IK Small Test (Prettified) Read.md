
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2531.32 | 0.479422 | 1443.54ms | 18245 | 160 | 173760 | 6873.79 | 0.0296328 | 2.00982 | 8.44204 | 1.56333 | 0.0014754 | 2.5692e-05 | 1.33598e-05 | 1(Win) | true |
| Jsonifier | 2191.99 | 0.147015 | 1539ms | 18245 | 4890 | 665953 | 7937.89 | 0.0518462 | 2.2766 | 9.06029 | 2.01025 | 0.00230401 | 3.46006e-05 | 1.38873e-05 | 2(Loss) | true |
| simdjson (ondemand) | 1868.32 | 0.097296 | 1678.11ms | 18245 | 2560 | 210192 | 9313.07 | 0.43175 | 2.70876 | 10.9403 | 1.81592 | 0.0020314 | 3.08518e-05 | 1.2011e-05 | 3(Loss) | true |
| Glaze | 1844.37 | 0.0688097 | 1693.39ms | 18245 | 4890 | 206063 | 9434 | 0.0693538 | 2.70793 | 11.5978 | 2.33763 | 0.00371291 | 3.50041e-05 | 1.39994e-05 | 4(Loss) | true |
