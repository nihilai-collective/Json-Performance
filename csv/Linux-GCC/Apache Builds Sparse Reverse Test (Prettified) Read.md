
----
### Apache Builds Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2420.6 | 0.118848 | 5631.99ms | 124597 | 40 | 136148 | 49089.1 | 0.0661623 | 2.08819 | 9.81558 | 1.86014 | 0.00547405 | 1.08349e-05 | 8.42717e-06 | 1(Win) | true |
| simdjson (ondemand) | 2115.32 | 0.0376261 | 6352.56ms | 124597 | 2560 | 1.14362e+06 | 56173.5 | 0.0144015 | 2.39446 | 10.088 | 1.8579 | 0.00629495 | 1.69735e-05 | 1.13836e-05 | 2(Loss) | true |
