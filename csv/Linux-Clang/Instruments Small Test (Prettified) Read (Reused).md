
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3704.94 | 0.19584 | 943.156ms | 7932 | 2560 | 40930.3 | 2041.75 | 0.187922 | 1.38972 | 5.86851 | 1.16982 | 0.000903431 | 3.74275e-05 | 1.28534e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 3074.1 | 0.220839 | 988.667ms | 7932 | 1280 | 37799.7 | 2460.73 | 0.0315681 | 1.67136 | 7.16087 | 1.14284 | 0.000639025 | 4.20567e-05 | 1.34936e-05 | 2(Loss) | true |
| Glaze | 2532.92 | 0.226679 | 1043.76ms | 7932 | 2560 | 117324 | 2986.49 | 0.230262 | 2.01499 | 8.50277 | 1.56732 | 0.0015268 | 4.25984e-05 | 1.55127e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1108.6 | 0.133553 | 1435.26ms | 7932 | 4890 | 406096 | 6823.48 | 0.155156 | 4.51662 | 18.664 | 2.58258 | 0.00147862 | 6.83468e-05 | 3.11183e-05 | 4(Loss) | true |
