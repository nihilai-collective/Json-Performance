
----
### Apache Builds Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2213.18 | 0.0399564 | 6112.24ms | 124597 | 1280 | 589067 | 53689.7 | 0.0786121 | 2.28931 | 10.0874 | 1.93029 | 0.00564533 | 3.77843e-05 | 3.09184e-05 | 1(Win) | true |
| simdjson (ondemand) | 2026.16 | 0.0351475 | 6610.52ms | 124597 | 1280 | 543837 | 58645.5 | 0.0120612 | 2.49641 | 10.3242 | 1.81518 | 0.00729175 | 6.66524e-06 | 3.1163e-06 | 2(Loss) | true |
