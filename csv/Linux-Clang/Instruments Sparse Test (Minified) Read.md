
----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4966.03 | 0.060376 | 2812.12ms | 108313 | 160 | 25234.3 | 20800.4 | 0.0243745 | 1.01974 | 5.50213 | 0.852455 | 0.000882108 | 7.96303e-06 | 5.71261e-06 | 1(Win) | true |
| simdjson (ondemand) | 4158.67 | 0.0660685 | 3215.38ms | 108313 | 640 | 172354 | 24838.6 | 0.00465527 | 1.21677 | 6.07936 | 0.765135 | 0.0014083 | 6.8234e-06 | 4.01037e-06 | 2(Loss) | true |
