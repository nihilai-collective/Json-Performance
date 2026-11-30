
----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6989.7 | 0.0714207 | 767.541ms | 3770 | 4890 | 659.969 | 514.379 | 0.189754 | 0.788369 | 3.16764 | 0.377719 | 0.000528334 | 1.9582e-05 | 3.63433e-06 | 1(Win) | true |
| simdjson (ondemand) | 6531.79 | 0.0864917 | 766.961ms | 3770 | 2560 | 580.24 | 550.439 | 0.0988113 | 0.845034 | 3.45942 | 0.354112 | 0.000533302 | 1.70963e-05 | 1.86505e-06 | 2(Loss) | true |
