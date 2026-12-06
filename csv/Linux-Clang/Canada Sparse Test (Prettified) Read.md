
----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 11865.8 | 0.123034 | 5574.68ms | 5373214 | 320 | 9.0339e+07 | 431854 | 0.187535 | 0.427436 | 1.91015 | 0.193734 | 0.000989668 | 0.0391916 | 3.77974e-06 | 1(Win) | true |
| simdjson (ondemand) | 10758.1 | 0.055443 | 6140.92ms | 5373214 | 640 | 4.46348e+07 | 476322 | 0.0155772 | 0.469327 | 2.15667 | 0.197935 | 0.000947861 | 0.0391758 | 9.09023e-07 | 2(Loss) | true |
