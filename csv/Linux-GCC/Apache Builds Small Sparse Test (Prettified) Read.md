
----
### Apache Builds Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3989.67 | 0.0898675 | 794.116ms | 3370 | 320 | 167.703 | 805.55 | 0.170204 | 1.37978 | 5.77923 | 0.882493 | 0.000490542 | 2.31825e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3025.68 | 0.0516533 | 815.752ms | 3370 | 4890 | 1472.04 | 1062.2 | 0.04076 | 1.76584 | 6.46766 | 1.06736 | 0.00030778 | 1.51099e-05 | 2.79138e-06 | 2(Loss) | true |
