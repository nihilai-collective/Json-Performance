
----
### Discord Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6015.29 | 0.0649678 | 828.571ms | 6701 | 4890 | 2329.55 | 1062.39 | 0.23787 | 0.883286 | 4.00358 | 0.534995 | 0.000451967 | 2.13929e-05 | 4.27248e-06 | 1(Win) | true |
| simdjson (ondemand) | 5139.84 | 0.0564853 | 849.952ms | 6701 | 4890 | 2411.91 | 1243.34 | 0.0567767 | 1.02342 | 4.33458 | 0.531712 | 0.000622378 | 1.93177e-05 | 4.33351e-06 | 2(Loss) | true |
