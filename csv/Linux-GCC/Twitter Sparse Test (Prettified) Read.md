
----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8488.82 | 0.0247155 | 4786.69ms | 360584 | 4890 | 490192 | 40509.7 | 0.0181521 | 0.594648 | 2.97249 | 0.358191 | 0.000891522 | 2.10406e-06 | 1.03161e-06 | 1(Win) | true |
| simdjson (ondemand) | 7442.97 | 0.0211571 | 5358.03ms | 360584 | 640 | 61152.5 | 46201.9 | 0.00368951 | 0.679476 | 3.30412 | 0.337339 | 0.000970041 | 1.34331e-06 | 3.85659e-07 | 2(Loss) | true |
