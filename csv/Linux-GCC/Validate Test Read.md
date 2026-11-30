
----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2770.01 | 0.319086 | 5779.53ms | 631514 | 40 | 1.92522e+07 | 217422 | 0.196542 | 1.8215 | 8.29542 | 1.35795 | 0.0101523 | 9.26345e-06 | 7.75913e-06 | 1(Win) | true |
| Glaze | 2179.39 | 0.0630501 | 7235.14ms | 631514 | 1280 | 3.88577e+07 | 276343 | 0.118323 | 2.31241 | 9.80782 | 1.64384 | 0.00943469 | 6.72738e-06 | 4.94595e-06 | 2(Loss) | true |
