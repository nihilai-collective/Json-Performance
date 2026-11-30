
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1733.48 | 0.152129 | 73.9545ms | 1213 | 30 | 30.9195 | 667.333 | 0.0949953 | 1.37175 | 1(Win) | true |
| simdjson (reflection) | 994.675 | 0.0705428 | 118.231ms | 1213 | 40 | 26.9231 | 1163 | 0.268694 | 2.43108 | 2(Loss) | true |
| Glaze | 950.481 | 0.077436 | 127.226ms | 1213 | 80 | 71.0576 | 1217.08 | 0.0205368 | 2.54044 | 3(Loss) | true |
| simdjson (ondemand) | 306.748 | 0.0587062 | 385.137ms | 1213 | 160 | 784.233 | 3771.19 | 0.374304 | 8.01425 | 4(Loss) | true |
