
----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6637.23 | 0.040779 | 825.953ms | 7932 | 4890 | 1056.27 | 1139.71 | 0.063069 | 0.801496 | 3.57426 | 0.48651 | 0.00050555 | 2.12955e-05 | 5.18208e-06 | 1(Win) | true |
| simdjson (ondemand) | 6117.91 | 0.042735 | 837.558ms | 7932 | 640 | 178.693 | 1236.46 | 0.0834731 | 0.8689 | 3.80825 | 0.430535 | 0.000753081 | 1.04403e-05 | 1.96987e-07 | 2(Loss) | true |
