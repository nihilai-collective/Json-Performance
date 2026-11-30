
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2986.31 | 0.102608 | 1424.1ms | 18245 | 4890 | 174781 | 5826.52 | 0.0880112 | 1.69897 | 7.37184 | 1.31803 | 0.00142032 | 2.50062e-05 | 9.00042e-06 | 1(Win) | true |
| Jsonifier | 2551.6 | 0.0889515 | 1539.72ms | 18245 | 30 | 1103.8 | 6819.17 | 0.141468 | 1.99463 | 7.99287 | 1.76572 | 0.00221979 | 1.09619e-05 | 0 | 2(Loss) | true |
| Glaze | 2066.18 | 0.147357 | 1686.49ms | 18245 | 640 | 98553.2 | 8421.23 | 0.46748 | 2.45366 | 10.5786 | 2.10417 | 0.00341121 | 2.95458e-05 | 1.1647e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2005.39 | 0.0704214 | 1716.09ms | 18245 | 4890 | 182561 | 8676.49 | 0.0645012 | 2.51974 | 10.3607 | 1.67952 | 0.00179291 | 5.26463e-05 | 2.18005e-05 | 4(Loss) | true |
