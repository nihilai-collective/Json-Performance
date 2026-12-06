
----
### Large Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3969.92 | 0.212202 | 7909.02ms | 10548466 | 80 | 2.31315e+09 | 2.53401e+06 | 0.0442098 | 1.27718 | 4.33417 | 0.708911 | 0.0112781 | 0.0172874 | 0.000336039 | 1(Win) | true |
| simdjson (ondemand) | 3532.2 | 0.0942586 | 8861.47ms | 10548466 | 160 | 1.15305e+09 | 2.84803e+06 | 0.102189 | 1.43458 | 4.65321 | 0.757962 | 0.00881923 | 0.0175221 | 0.000766606 | 2(Loss) | true |
