
----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7438.91 | 0.0234147 | 3077.75ms | 183677 | 2560 | 77822.9 | 23547.5 | 0.0953253 | 0.682564 | 3.71896 | 0.5023 | 0.000505601 | 1.26751e-06 | 1.72262e-07 | 1(Win) | true |
| simdjson (ondemand) | 6522.98 | 0.0303636 | 3422.09ms | 183677 | 2560 | 170202 | 26854 | 0.116367 | 0.782771 | 4.06314 | 0.477496 | 0.000767224 | 2.26493e-06 | 9.6552e-07 | 2(Loss) | true |
