
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1447.83 | 0.17312 | 7186.94ms | 7351818 | 30 | 2.1085e+09 | 4.84259e+06 | 0.0142961 | 3.48253 | 15.1767 | 3.09521 | 0.0101421 | 0.184053 | 0.00381902 | 1(Win) | true |
| simdjson (ondemand) DID NOT CONVERGE | 899.551 | 0.513194 | 5438.96ms | 7351818 | 40 | 6.39972e+10 | 7.79415e+06 | 8.08317 | 5.60373 | 27.0866 | 5.31359 | 0.0106549 | 0.436033 | 0.00624075 | -(Loss) | false |
