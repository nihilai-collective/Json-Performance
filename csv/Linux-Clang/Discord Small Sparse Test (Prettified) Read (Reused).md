
----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5774.2 | 0.0667002 | 831.441ms | 6701 | 4890 | 2664.76 | 1106.75 | 0.0591451 | 0.920945 | 3.9912 | 0.563797 | 0.000409761 | 2.05994e-05 | 9.91825e-06 | 1(Win) | true |
| simdjson (ondemand) | 5423.78 | 0.174617 | 838.895ms | 6701 | 40 | 169.321 | 1178.25 | 0.0410045 | 0.981689 | 4.32577 | 0.525892 | 0.000149231 | 7.46157e-06 | 0 | 2(Loss) | true |
