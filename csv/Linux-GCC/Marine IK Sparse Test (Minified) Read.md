
----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4430.89 | 0.0775609 | 5108.44ms | 1834197 | 320 | 3.00017e+07 | 394780 | 0.151061 | 1.14285 | 5.76949 | 0.914935 | 0.00609648 | 0.0754926 | 3.40919e-06 | 1(Win) | true |
| simdjson (ondemand) | 4291.92 | 0.0453476 | 5268.84ms | 1834197 | 30 | 1.02475e+06 | 407563 | 0.0442091 | 1.17641 | 6.52919 | 0.874489 | 0.00366178 | 0.0753314 | 9.86808e-06 | 2(Loss) | true |
