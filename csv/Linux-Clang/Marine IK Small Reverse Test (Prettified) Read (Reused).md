
----
### Marine IK Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1481.11 | 0.114361 | 1979.19ms | 18245 | 320 | 57759.2 | 11747.8 | 0.00356436 | 3.44304 | 15.2545 | 3.20581 | 0.00318906 | 2.72335e-05 | 9.59167e-06 | 1(Win) | true |
| simdjson (ondemand) | 952.073 | 0.0718744 | 2671.3ms | 18245 | 160 | 27606.8 | 18275.7 | 0.0833769 | 5.42062 | 26.821 | 5.21266 | 0.00471876 | 2.19238e-05 | 1.02768e-05 | 2(Loss) | true |
