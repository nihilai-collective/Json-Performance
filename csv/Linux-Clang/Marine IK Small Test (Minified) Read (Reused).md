
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 827.786 | 0.0922848 | 1351.19ms | 4604 | 640 | 15334.7 | 5304.17 | 0.147064 | 6.22881 | 26.672 | 5.21547 | 0.00548776 | 3.12228e-05 | 3.73317e-06 | 1(Win) | true |
| simdjson (ondemand) | 605.784 | 0.0949492 | 1546.82ms | 4604 | 4890 | 231594 | 7247.99 | 0.0165679 | 8.45326 | 34.8269 | 6.11946 | 0.0100781 | 0.000235014 | 0.000136318 | 2(Loss) | true |
