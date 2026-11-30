
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2555.01 | 0.0992513 | 8565.67ms | 7351818 | 80 | 5.93428e+08 | 2.74412e+06 | 0.169618 | 1.97425 | 8.33886 | 1.5172 | 0.0105405 | 0.0567345 | 0.00388762 | 1(Win) | true |
| simdjson (ondemand) | 2182.72 | 0.101148 | 10056.7ms | 7351818 | 80 | 8.4449e+08 | 3.21215e+06 | 0.104377 | 2.30468 | 9.56743 | 1.57105 | 0.0109624 | 0.0588648 | 0.00156794 | 2(Loss) | true |
