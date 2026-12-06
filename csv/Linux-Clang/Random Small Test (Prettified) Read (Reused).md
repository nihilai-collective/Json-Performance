
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2132.41 | 0.181888 | 1147.46ms | 8051 | 160 | 6862.57 | 3600.64 | 0.136794 | 2.4428 | 10.3715 | 1.76388 | 0.00163178 | 2.09601e-05 | 7.76301e-07 | 1(Win) | true |
| simdjson (ondemand) | 1975.87 | 0.169035 | 1160.32ms | 8051 | 30 | 1294.37 | 3885.9 | 0.040333 | 2.63527 | 10.6037 | 1.63421 | 0.00251315 | 3.72625e-05 | 8.28054e-06 | 2(Loss) | true |
