
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2456.97 | 0.0468149 | 6468.95ms | 631514 | 640 | 8.42777e+06 | 245122 | 0.020671 | 2.06038 | 6.03708 | 1.06269 | 0.00801043 | 0.0217239 | 0.000382021 | 1(Win) | true |
| simdjson (reflection) | 2080.61 | 0.111547 | 7609.58ms | 631514 | 640 | 6.67236e+07 | 289462 | 0.308982 | 2.42705 | 7.84041 | 1.1342 | 0.00992707 | 0.0357535 | 0.000264632 | 2(Loss) | true |
| Jsonifier (two-stage) | 1977.93 | 0.10275 | 7968.65ms | 631514 | 320 | 3.13229e+07 | 304489 | 0.192232 | 2.57299 | 7.64235 | 1.14664 | 0.0150348 | 0.0375583 | 0.000305847 | 3(Loss) | true |
| Glaze | 1859.82 | 0.0418231 | 8452.9ms | 631514 | 640 | 1.17392e+07 | 323827 | 0.0947699 | 2.71153 | 9.29256 | 1.71695 | 0.0105818 | 0.0181903 | 0.000205639 | 4(Loss) | true |
| simdjson (ondemand) | 1529.16 | 0.138975 | 5125.98ms | 631514 | 320 | 9.58707e+07 | 393849 | 0.0685488 | 3.31115 | 10.0465 | 2.04849 | 0.0106038 | 0.0488159 | 0.000414376 | 5(Loss) | true |
