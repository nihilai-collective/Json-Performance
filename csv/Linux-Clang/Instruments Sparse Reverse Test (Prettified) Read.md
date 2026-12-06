
----
### Instruments Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4883.87 | 0.0167902 | 4313.27ms | 183677 | 4890 | 177339 | 35866.7 | 0.273038 | 1.03762 | 5.2909 | 0.901251 | 0.00118473 | 7.21793e-06 | 4.26306e-06 | 1(Win) | true |
| simdjson (ondemand) | 3992.84 | 0.0340996 | 5117.16ms | 183677 | 2560 | 572906 | 43870.5 | 0.155683 | 1.26989 | 6.58795 | 0.957703 | 0.00200558 | 5.54642e-06 | 3.62389e-06 | 2(Loss) | true |
