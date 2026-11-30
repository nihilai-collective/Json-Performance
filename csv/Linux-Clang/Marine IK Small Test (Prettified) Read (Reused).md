
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2922.04 | 0.0573863 | 1404.55ms | 18245 | 640 | 7473.3 | 5954.68 | 0.0905505 | 1.77506 | 7.62439 | 1.3704 | 0.00142839 | 7.45067e-06 | 5.13839e-07 | 1(Win) | true |
| simdjson (ondemand) | 2198.9 | 0.176338 | 1614.8ms | 18245 | 30 | 5841.07 | 7912.97 | 0.0442116 | 2.35574 | 9.70551 | 1.58334 | 0.00284644 | 2.00968e-05 | 1.09619e-05 | 2(Loss) | true |
