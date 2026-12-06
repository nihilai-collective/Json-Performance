
----
### Random Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2263.52 | 0.0422858 | 934.605ms | 5094 | 4890 | 4027.61 | 2146.22 | 0.0189854 | 2.29052 | 10.1294 | 1.7395 | 0.00152363 | 4.57252e-05 | 1.40508e-05 | 1(Win) | true |
| simdjson (ondemand) | 1908.92 | 0.0989132 | 975.228ms | 5094 | 640 | 4055.37 | 2544.9 | 0.0979631 | 2.68851 | 10.9534 | 1.7268 | 0.00217965 | 2.48454e-05 | 1.22693e-06 | 2(Loss) | true |
