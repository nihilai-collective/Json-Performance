
----
### Google Maps Response Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 20242.8 | 0.0526928 | 878.751ms | 31235 | 2560 | 1539.17 | 1471.54 | 0.136628 | 0.257026 | 0.756619 | 0.0838483 | 3.21029e-05 | 1.4657e-05 | 6.51563e-06 | 1(Win) | true |
| Glaze | 6614.52 | 0.051675 | 1187.96ms | 31235 | 4890 | 26482.4 | 4503.43 | 0.104718 | 0.762623 | 3.7522 | 0.631279 | 0.000701497 | 1.87444e-05 | 6.86792e-06 | 2(Loss) | true |
| simdjson (reflection) | 532.999 | 0.114336 | 6350.07ms | 31235 | 4890 | 1.99666e+07 | 55887.5 | 0.290714 | 9.37382 | 38.2523 | 7.0462 | 0.0156321 | 0.000137823 | 9.09197e-05 | 3(Loss) | true |
