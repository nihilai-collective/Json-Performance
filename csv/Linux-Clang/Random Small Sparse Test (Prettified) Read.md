
----
### Random Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3728.59 | 0.0591934 | 929.356ms | 8150 | 1280 | 1948.87 | 2084.55 | 0.205743 | 1.40245 | 5.87926 | 0.992638 | 0.00153691 | 1.45706e-05 | 3.83436e-07 | 1(Win) | true |
| simdjson (ondemand) | 3327.85 | 0.135276 | 947.727ms | 8150 | 80 | 798.577 | 2335.57 | 0.0192635 | 1.57604 | 6.56577 | 0.977791 | 0.00186503 | 1.99387e-05 | 1.38037e-05 | 2(Loss) | true |
