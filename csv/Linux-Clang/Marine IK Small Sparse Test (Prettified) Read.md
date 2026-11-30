
----
### Marine IK Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10124 | 0.0973781 | 887.877ms | 18245 | 4890 | 13696.6 | 1718.66 | 0.39162 | 0.520434 | 2.43097 | 0.292025 | 0.000207402 | 1.13094e-05 | 3.64276e-06 | 1(Win) | true |
| simdjson (ondemand) | 9757.89 | 0.0952174 | 887.986ms | 18245 | 40 | 115.31 | 1783.15 | 0.126341 | 0.539922 | 2.66336 | 0.283968 | 0.000338449 | 5.48095e-06 | 0 | 2(Loss) | true |
