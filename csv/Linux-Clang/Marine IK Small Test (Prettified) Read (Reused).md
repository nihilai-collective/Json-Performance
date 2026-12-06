
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3339.02 | 0.0640725 | 1315.05ms | 18245 | 1280 | 14269.3 | 5211.05 | 0.0443215 | 1.5526 | 6.66868 | 1.1738 | 0.000487805 | 1.25462e-05 | 2.22664e-06 | 1(Win) | true |
| simdjson (ondemand) | 2729.73 | 0.0319419 | 1429.27ms | 18245 | 4890 | 20271.1 | 6374.18 | 0.139503 | 1.87948 | 7.76388 | 1.20417 | 0.00119107 | 2.14643e-05 | 7.92441e-06 | 2(Loss) | true |
