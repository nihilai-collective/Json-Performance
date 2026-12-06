
----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8348.02 | 0.0999133 | 1465.25ms | 65103 | 160 | 8834.9 | 7437.34 | 0.0115955 | 0.620231 | 2.72278 | 0.357741 | 0.000709549 | 8.35215e-06 | 4.70408e-06 | 1(Win) | true |
| simdjson (ondemand) | 7479.59 | 0.0336087 | 1549.85ms | 65103 | 2560 | 19924.6 | 8300.86 | 0.0604288 | 0.686615 | 2.98089 | 0.351535 | 0.000808052 | 3.34806e-06 | 7.02013e-07 | 2(Loss) | true |
