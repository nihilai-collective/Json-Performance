
----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8692.59 | 0.0292583 | 5859.02ms | 466906 | 4890 | 1.09842e+06 | 51224.8 | 0.00675317 | 0.581483 | 2.97568 | 0.392966 | 0.000755697 | 2.07343e-06 | 9.0094e-07 | 1(Win) | true |
| simdjson (ondemand) | 6961.39 | 0.0293028 | 7129.55ms | 466906 | 1280 | 449671 | 63963.7 | 0.00415135 | 0.726023 | 3.62613 | 0.379582 | 0.000930295 | 4.4224e-06 | 2.78094e-06 | 2(Loss) | true |
