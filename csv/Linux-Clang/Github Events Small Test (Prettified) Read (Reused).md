
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1810.29 | 0.123295 | 842.045ms | 2158 | 160 | 314.355 | 1136.85 | 0.0384687 | 2.95038 | 10.3753 | 1.89064 | 0.000463392 | 0.000182461 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1676.98 | 0.0730287 | 846.747ms | 2158 | 2560 | 2056.25 | 1227.23 | 0.0467999 | 3.16645 | 12.1321 | 1.97451 | 0.00055245 | 7.76544e-05 | 1.12228e-05 | 2(Loss) | true |
