
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2467.5 | 0.0736818 | 8881.88ms | 7351818 | 80 | 3.50661e+08 | 2.84144e+06 | 0.215955 | 2.0386 | 8.52954 | 1.53647 | 0.0108371 | 0.0615233 | 0.000495355 | 1(Win) | true |
| simdjson (reflection) | 2393.33 | 0.0991442 | 9100.34ms | 7351818 | 80 | 6.74851e+08 | 2.92949e+06 | 0.075374 | 2.07438 | 9.06235 | 1.5223 | 0.00774141 | 0.0585192 | 0.000589662 | 2(Loss) | true |
| Jsonifier | 2272.45 | 0.115463 | 9563.08ms | 7351818 | 30 | 3.80722e+08 | 3.08533e+06 | 0.0479622 | 2.19753 | 8.58277 | 1.88099 | 0.00797257 | 0.0340047 | 0.000829681 | 3(Loss) | true |
| Glaze | 2038.2 | 0.145261 | 5215.49ms | 7351818 | 30 | 7.49064e+08 | 3.43993e+06 | 1.42647 | 2.46758 | 11.2408 | 2.23951 | 0.00902221 | 0.0332044 | 0.000606771 | 4(Loss) | true |
| simdjson (ondemand) | 2005.66 | 0.119321 | 5246.57ms | 7351818 | 80 | 1.39187e+09 | 3.49573e+06 | 0.369902 | 2.50029 | 10.3806 | 1.82108 | 0.00896347 | 0.0612832 | 0.00126998 | 5(Loss) | true |
