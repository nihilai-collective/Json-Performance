
----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8970 | 0.0874632 | 1414.31ms | 65103 | 320 | 11727.8 | 6921.63 | 0.144716 | 0.573553 | 2.72336 | 0.335038 | 0.000548314 | 3.07206e-06 | 3.36006e-07 | 1(Win) | true |
| simdjson (ondemand) | 7615.03 | 0.0603546 | 1538.94ms | 65103 | 40 | 968.589 | 8153.23 | 0.0588048 | 0.679868 | 3.04834 | 0.357541 | 0.000862095 | 1.15202e-06 | 0 | 2(Loss) | true |
