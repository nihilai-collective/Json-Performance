
----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5305.21 | 0.0789921 | 770.509ms | 3223 | 320 | 67.0243 | 579.372 | 0.187889 | 1.03777 | 4.67173 | 0.70152 | 0.000623449 | 2.03615e-05 | 1.93919e-06 | 1(Win) | true |
| simdjson (ondemand) | 4275.96 | 0.0311358 | 788.284ms | 3223 | 1280 | 64.1185 | 718.831 | 0.0816631 | 1.27261 | 5.53025 | 0.685386 | 0.000941718 | 1.55135e-05 | 2.42398e-06 | 2(Loss) | true |
