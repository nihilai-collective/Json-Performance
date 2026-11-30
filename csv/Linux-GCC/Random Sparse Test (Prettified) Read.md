
----
### Random Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3670.13 | 0.0745817 | 9317.72ms | 676745 | 40 | 688036 | 175850 | 0.129705 | 1.37694 | 6.16775 | 1.05004 | 0.00523258 | 0.000393206 | 7.078e-05 | 1(Win) | true |
| simdjson (ondemand) | 3134.7 | 0.0336658 | 5436.19ms | 676745 | 160 | 768698 | 205887 | 0.00841552 | 1.61211 | 6.94435 | 1.10334 | 0.00468185 | 0.00503459 | 2.02994e-05 | 2(Loss) | true |
