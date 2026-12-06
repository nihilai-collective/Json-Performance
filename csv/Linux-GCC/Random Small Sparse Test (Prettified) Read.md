
----
### Random Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3217.72 | 0.144919 | 975.513ms | 8051 | 1280 | 15306.2 | 2386.17 | 0.0459563 | 1.61878 | 7.118 | 1.15352 | 0.00101404 | 4.65781e-05 | 2.12512e-05 | 1(Win) | true |
| simdjson (ondemand) | 2858.29 | 0.113837 | 990.374ms | 8051 | 30 | 280.53 | 2686.23 | 0.140025 | 1.79606 | 7.35784 | 1.09204 | 0.00186726 | 0.000165611 | 4.96833e-05 | 2(Loss) | true |
