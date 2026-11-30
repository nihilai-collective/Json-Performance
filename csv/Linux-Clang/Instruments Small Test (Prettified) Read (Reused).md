
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 2542.32 | 0.102186 | 1027.45ms | 7932 | 160 | 1479.12 | 2975.44 | 0.123453 | 2.06151 | 9.61649 | 1.34128 | 0.000594112 | 9.45537e-06 | 7.87948e-07 | 1(Win) | true |
| Jsonifier (generic) | 2436.69 | 0.188364 | 1029.08ms | 7932 | 30 | 1025.84 | 3104.43 | 0.0268361 | 2.10284 | 8.84254 | 1.58232 | 0.000890906 | 3.36191e-05 | 3.36191e-05 | 2(Loss) | true |
