
----
### Random Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3104.43 | 0.136229 | 968.562ms | 8150 | 30 | 348.989 | 2503.67 | 0.236425 | 1.68517 | 7.53975 | 1.35742 | 0.00234765 | 4.49898e-05 | 2.45399e-05 | 1(Win) | true |
| simdjson (ondemand) | 2384.82 | 0.0630885 | 1057.58ms | 8150 | 640 | 2705.72 | 3259.13 | 0.0813877 | 2.18513 | 8.92712 | 1.51178 | 0.00469402 | 1.15031e-05 | 3.83436e-07 | 2(Loss) | true |
