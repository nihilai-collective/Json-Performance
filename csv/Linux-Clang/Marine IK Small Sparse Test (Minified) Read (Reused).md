
----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4097.5 | 0.125711 | 822.367ms | 4604 | 4890 | 8873.41 | 1071.56 | 0.385492 | 1.30115 | 6.42463 | 0.994353 | 0.000723875 | 1.77227e-05 | 2.2653e-06 | 1(Win) | true |
| simdjson (ondemand) | 4015.84 | 0.0348935 | 826.55ms | 4604 | 640 | 93.1512 | 1093.35 | 0.0271454 | 1.32924 | 6.83036 | 0.942876 | 0.000462573 | 8.82385e-06 | 2.03627e-06 | 2(Loss) | true |
