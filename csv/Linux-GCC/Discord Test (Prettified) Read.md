
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2132.07 | 0.0179495 | 4492.84ms | 83958 | 4890 | 222195 | 37554.4 | 0.0564586 | 2.39137 | 10.5265 | 1.9377 | 0.00378446 | 1.69941e-05 | 9.04386e-06 | 1(Win) | true |
| simdjson (ondemand) | 1815.38 | 0.0720898 | 5160.15ms | 83958 | 320 | 323511 | 44105.8 | 0.0855024 | 2.81795 | 11.0555 | 1.90886 | 0.00930242 | 2.73574e-05 | 1.79033e-05 | 2(Loss) | true |
