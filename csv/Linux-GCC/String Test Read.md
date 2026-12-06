
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (stage-1) | 2354.92 | 0.029755 | 174.661ms | 4215 | 160 | 41.2748 | 1706.96 | 0.0428578 | 1.0355 | 1(Win) | true |
| Jsonifier (stage-1) | 2310.68 | 0.0787055 | 178.588ms | 4215 | 30 | 56.2402 | 1739.63 | 0.0978173 | 1.05397 | 2(Loss) | true |
