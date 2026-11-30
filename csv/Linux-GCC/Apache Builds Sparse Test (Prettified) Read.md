
----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3330.36 | 0.0581176 | 4302.19ms | 124597 | 1280 | 550377 | 35679.4 | 0.0166287 | 1.5185 | 7.18183 | 1.26478 | 0.00356571 | 1.02205e-05 | 6.34546e-06 | 1(Win) | true |
| simdjson (ondemand) | 2479.32 | 0.0345522 | 5540.48ms | 124597 | 2560 | 702004 | 47926.4 | 0.0365538 | 2.04081 | 8.14543 | 1.45136 | 0.0057501 | 2.1974e-05 | 1.60267e-05 | 2(Loss) | true |
