
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2416.96 | 0.0986844 | 964.073ms | 5839 | 640 | 3308.39 | 2303.93 | 0.0834831 | 2.16844 | 8.88765 | 1.52132 | 0.000727864 | 3.69284e-05 | 1.49854e-05 | 1(Win) | true |
| simdjson (ondemand) | 2127.82 | 0.0696914 | 999.7ms | 5839 | 1280 | 4257.69 | 2616.99 | 0.0181539 | 2.45708 | 9.57493 | 1.5638 | 0.00158284 | 3.26469e-05 | 1.07039e-05 | 2(Loss) | true |
