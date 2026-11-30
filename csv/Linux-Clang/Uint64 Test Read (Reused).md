
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1782.78 | 0.194213 | 789.961ms | 1213 | 2560 | 4065.58 | 648.879 | 0.0145061 | 3.02803 | 15.7082 | 2.6249 | 0.00156636 | 0.000351981 | 0.000142016 | 1(Win) | true |
| Glaze | 1123.2 | 0.187142 | 828.261ms | 1213 | 1280 | 4755.06 | 1029.92 | 0.025481 | 4.71861 | 25.3553 | 3.50701 | 0.00272117 | 0.000379354 | 0.00017905 | 2(Loss) | true |
| simdjson (ondemand) | 365.891 | 0.0607393 | 1044.52ms | 1213 | 4890 | 18033 | 3161.62 | 0.0649748 | 13.978 | 57.8895 | 11.7164 | 0.0148633 | 0.000228607 | 4.60249e-05 | 3(Loss) | true |
