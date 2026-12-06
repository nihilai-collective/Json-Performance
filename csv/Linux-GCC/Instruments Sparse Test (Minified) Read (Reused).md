
----
### Instruments Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5581.66 | 0.0198097 | 2592.13ms | 108313 | 4890 | 65720 | 18506.2 | 0.127656 | 0.920964 | 5.13239 | 0.7641 | 0.000678732 | 4.39346e-06 | 2.72444e-06 | 1(Win) | true |
| simdjson (ondemand) | 4739.18 | 0.018523 | 2914.26ms | 108313 | 4890 | 79705.2 | 21796 | 0.167676 | 1.07657 | 5.74632 | 0.729469 | 0.00102792 | 2.59039e-06 | 9.1381e-07 | 2(Loss) | true |
