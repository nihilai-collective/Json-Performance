
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 1973.77 | 0.36282 | 748.065ms | 905 | 1280 | 3221.78 | 437.273 | 0.23442 | 2.862 | 12.0442 | 2.93923 | 0.00118008 | 7.07873e-05 | 6.90608e-06 | 1(Win) | true |
| simdjson (stage-1) | 1094.54 | 0.131157 | 790.147ms | 905 | 1280 | 1369.06 | 788.525 | 0.0910682 | 4.94872 | 23.9227 | 5.47182 | 0.0068491 | 0.000141575 | 6.12914e-05 | 2(Loss) | true |
