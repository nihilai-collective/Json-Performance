
----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6840.66 | 0.0232089 | 3282.79ms | 183677 | 2560 | 90419.5 | 25606.9 | 0.261172 | 0.743793 | 3.79944 | 0.532478 | 0.000525277 | 2.32448e-06 | 1.20158e-06 | 1(Win) | true |
| simdjson (ondemand) | 6189.74 | 0.0202291 | 3558.17ms | 183677 | 4890 | 160261 | 28299.8 | 0.0181514 | 0.823119 | 4.09804 | 0.47344 | 0.00135788 | 2.28573e-06 | 4.80972e-07 | 2(Loss) | true |
