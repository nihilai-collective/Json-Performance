
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3531.97 | 0.289002 | 222.446ms | 7932 | 80 | 3064.96 | 2141.74 | 0.127654 | 0.692351 | 1(Win) | true |
| Jsonifier (two-stage) | 3258.82 | 0.142454 | 237.608ms | 7932 | 40 | 437.372 | 2321.25 | 0.104219 | 0.750712 | 2(Loss) | true |
| Glaze | 2002.81 | 0.0631434 | 388.884ms | 7932 | 40 | 227.512 | 3776.97 | 0.249795 | 1.22755 | 3(Loss) | true |
| simdjson (ondemand) | 966.36 | 0.0593443 | 807.143ms | 7932 | 40 | 863.189 | 7827.88 | 0.012883 | 2.55295 | 4(Loss) | true |
