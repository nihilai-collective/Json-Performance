
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2110.1 | 0.0654991 | 779.552ms | 1213 | 640 | 82.5212 | 548.223 | 0.0362096 | 2.57105 | 11.958 | 1.97115 | 0.0023869 | 9.14571e-05 | 1.41694e-05 | 1(Win) | true |
| simdjson (reflection) | 1015.21 | 0.188695 | 836.529ms | 1213 | 40 | 184.922 | 1139.47 | 0.0124342 | 5.06667 | 25.202 | 5.83759 | 0.00197857 | 0.00010305 | 0 | 2(Loss) | true |
| Glaze | 877.054 | 0.0460599 | 859.049ms | 1213 | 4890 | 1804.78 | 1318.97 | 0.0343146 | 5.89497 | 21.6867 | 3.00165 | 0.00157951 | 0.000188483 | 6.17037e-05 | 3(Loss) | true |
| simdjson (ondemand) | 377.771 | 0.0537011 | 1033.53ms | 1213 | 80 | 216.331 | 3062.19 | 0.0567727 | 13.5691 | 57.2605 | 11.4947 | 0.00555441 | 0.000360676 | 0.000185491 | 4(Loss) | true |
