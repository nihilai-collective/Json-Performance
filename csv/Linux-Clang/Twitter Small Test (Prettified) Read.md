
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2743.8 | 0.0500504 | 850.897ms | 3770 | 4890 | 2103.3 | 1310.35 | 0.119022 | 1.91787 | 7.17427 | 1.19867 | 0.000343471 | 3.87843e-05 | 1.35609e-05 | 1(Win) | true |
| simdjson (ondemand) | 2566.75 | 0.0813886 | 861.634ms | 3770 | 160 | 207.953 | 1400.74 | 0.0379119 | 2.06633 | 7.7679 | 1.16233 | 0.000333223 | 3.64721e-05 | 0 | 2(Loss) | true |
