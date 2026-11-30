
----
### Instruments Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4777.23 | 0.150669 | 4387.39ms | 183677 | 320 | 976690 | 36667.3 | 0.0609736 | 1.06076 | 5.33269 | 0.898011 | 0.000852652 | 3.23258e-06 | 1.85448e-06 | 1(Win) | true |
| simdjson (ondemand) | 3963.72 | 0.040187 | 5158.77ms | 183677 | 2560 | 807450 | 44192.9 | 0.0983999 | 1.27574 | 6.58515 | 0.957398 | 0.00180426 | 1.27963e-05 | 9.62117e-06 | 2(Loss) | true |
