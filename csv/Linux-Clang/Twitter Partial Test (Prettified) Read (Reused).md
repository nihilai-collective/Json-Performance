
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 9575.5 | 0.0985072 | 7164.39ms | 631514 | 1280 | 4.91348e+06 | 62895.8 | 0.0754133 | 0.522068 | 2.7008 | 0.316972 | 0.000680986 | 7.07848e-05 | 6.25357e-06 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 9554.46 | 0.0991263 | 7164.21ms | 631514 | 1280 | 4.99737e+06 | 63034.3 | 0.362304 | 0.521797 | 2.7008 | 0.316975 | 0.000678429 | 5.29902e-05 | 5.8577e-06 | 1(Tie) | true |
| simdjson (ondemand) | 8372.67 | 0.0470711 | 8019.13ms | 631514 | 2560 | 2.93486e+06 | 71931.5 | 0.142679 | 0.601618 | 2.88015 | 0.290636 | 0.000594209 | 0.000754579 | 7.55439e-06 | 3(Loss) | true |
| Glaze | 4065.49 | 0.0419819 | 7989.79ms | 631514 | 2560 | 9.90157e+06 | 148139 | 0.116619 | 1.24005 | 5.31445 | 0.937357 | 0.00124985 | 6.72349e-05 | 1.57527e-05 | 4(Loss) | true |
