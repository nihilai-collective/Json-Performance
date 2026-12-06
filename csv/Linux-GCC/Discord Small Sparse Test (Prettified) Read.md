
----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5366.23 | 0.0680248 | 836.976ms | 6701 | 2560 | 1680.02 | 1190.89 | 0.0317087 | 0.98857 | 4.39755 | 0.622892 | 0.000439475 | 1.97032e-05 | 3.14785e-06 | 1(Win) | true |
| simdjson (ondemand) | 4714.99 | 0.0529835 | 852.818ms | 6701 | 320 | 165.024 | 1355.37 | 0.050468 | 1.12487 | 4.73049 | 0.620504 | 0.000152962 | 2.56492e-05 | 1.0726e-05 | 2(Loss) | true |
