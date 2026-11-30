
----
### Apache Builds Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1508.56 | 0.0222602 | 8631.57ms | 124597 | 4890 | 1.50334e+06 | 78767 | 0.077128 | 3.35966 | 15.931 | 3.17794 | 0.00782761 | 1.44728e-05 | 8.92366e-06 | 1(Win) | true |
| simdjson (ondemand) | 904.141 | 0.121588 | 7021.1ms | 124597 | 80 | 2.04274e+06 | 131423 | 0.107707 | 5.58959 | 25.9958 | 5.32337 | 0.00974201 | 5.95921e-05 | 5.0262e-05 | 2(Loss) | true |
