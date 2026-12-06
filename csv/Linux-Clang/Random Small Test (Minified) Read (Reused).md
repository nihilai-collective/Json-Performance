
----
### Random Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1442.6 | 0.0353656 | 1119.73ms | 5094 | 4890 | 6935.8 | 3367.54 | 0.145241 | 3.60967 | 15.5079 | 2.73989 | 0.0032334 | 4.28749e-05 | 1.16019e-05 | 1(Win) | true |
| simdjson (ondemand) | 1286.47 | 0.210992 | 1145.12ms | 5094 | 30 | 1904.46 | 3776.23 | 0.430847 | 4.04957 | 16.0257 | 2.55379 | 0.00378877 | 2.61746e-05 | 0 | 2(Loss) | true |
