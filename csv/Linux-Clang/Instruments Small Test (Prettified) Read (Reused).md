
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3998.33 | 0.0434196 | 196.459ms | 7932 | 160 | 107.969 | 1891.92 | 0.019825 | 0.610542 | 1(Win) | true |
| Jsonifier (two-stage) | 3801.11 | 0.270572 | 203.741ms | 7932 | 2560 | 74224.6 | 1990.09 | 0.16138 | 0.642426 | 2(Loss) | true |
| Glaze | 2244.67 | 0.0346147 | 350.769ms | 7932 | 80 | 108.861 | 3370 | 0.16496 | 1.0945 | 3(Loss) | true |
| simdjson (ondemand) | 1087.47 | 0.060374 | 717.674ms | 7932 | 40 | 705.497 | 6956.12 | 0.0207208 | 2.26826 | 4(Loss) | true |
