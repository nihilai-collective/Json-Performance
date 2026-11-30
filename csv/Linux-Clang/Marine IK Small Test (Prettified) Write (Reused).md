
----
### Marine IK Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6806.23 | 0.352573 | 1089.95ms | 24893 | 640 | 96787.2 | 3487.95 | 0.0773347 | 0.751718 | 2.72852 | 0.447556 | 0.000223268 | 1.1926e-05 | 3.26397e-06 | 1(Win) | true |
| Glaze | 3881.72 | 0.0969368 | 1347.79ms | 24579 | 4890 | 167558 | 6038.65 | 0.200867 | 1.30223 | 3.59408 | 0.447374 | 0.000354077 | 1.63989e-05 | 5.63269e-06 | 2(Loss) | true |
