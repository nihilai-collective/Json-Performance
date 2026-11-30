
----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6143.34 | 0.236647 | 822.005ms | 6701 | 640 | 3878.4 | 1040.24 | 0.0435405 | 0.868301 | 3.88718 | 0.529623 | 0.000450259 | 1.04928e-05 | 9.32697e-07 | 1(Win) | true |
| simdjson (ondemand) | 5290.87 | 0.0730432 | 845.149ms | 6701 | 2560 | 1992.62 | 1207.85 | 0.0222454 | 1.00178 | 4.32995 | 0.52813 | 0.000660816 | 1.92369e-05 | 6.06253e-06 | 2(Loss) | true |
