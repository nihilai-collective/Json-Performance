
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2091.18 | 0.0766801 | 8074.14ms | 676745 | 1280 | 7.16875e+07 | 308627 | 0.0462101 | 2.41382 | 11.0162 | 2.06298 | 0.00652469 | 0.0264751 | 0.000159652 | 1(Win) | true |
| simdjson (ondemand) | 1633.8 | 0.0661413 | 5126.68ms | 676745 | 320 | 2.18448e+07 | 395027 | 0.0478899 | 3.08876 | 12.6209 | 2.30651 | 0.00955365 | 0.0405848 | 6.2131e-05 | 2(Loss) | true |
