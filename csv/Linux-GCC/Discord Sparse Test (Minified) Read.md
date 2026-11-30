
----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2464.47 | 0.0816623 | 2918.81ms | 56369 | 2560 | 812300 | 21813.1 | 0.126911 | 2.04961 | 9.53421 | 1.71154 | 0.00447205 | 2.9015e-05 | 1.6285e-05 | 1(Win) | true |
| simdjson (ondemand) | 2102.78 | 0.117987 | 3303.87ms | 56369 | 640 | 582294 | 25565.1 | 0.111612 | 2.4031 | 10.1136 | 1.69141 | 0.00581908 | 2.89942e-05 | 1.6382e-05 | 2(Loss) | true |
