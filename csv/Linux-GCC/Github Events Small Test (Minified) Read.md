
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2318.96 | 0.139894 | 789.981ms | 1691 | 80 | 75.7158 | 695.425 | 0.118773 | 2.34681 | 7.55943 | 1.38794 | 0.000591366 | 6.65287e-05 | 0 | 1(Win) | true |
| Glaze | 1973.07 | 0.238183 | 800.872ms | 1691 | 80 | 303.188 | 817.337 | 0.0596805 | 2.73907 | 10.1094 | 1.98581 | 0.00113099 | 0.000110881 | 7.39208e-06 | 2(Loss) | true |
| simdjson (reflection) | 1820.82 | 0.155608 | 810.904ms | 1691 | 160 | 303.904 | 885.681 | 0.00352823 | 2.95818 | 9.87995 | 1.644 | 0.00120121 | 0.000147842 | 0 | 3(Loss) | true |
| Jsonifier (two-stage) | 1767.08 | 0.124532 | 818.415ms | 1691 | 80 | 103.329 | 912.612 | 0.116289 | 3.04235 | 10.5074 | 1.71969 | 0.000591366 | 6.65287e-05 | 1.47842e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1534.01 | 0.180472 | 828.618ms | 1691 | 4890 | 17601.9 | 1051.28 | 0.0656499 | 3.47275 | 10.5766 | 1.70077 | 0.0015026 | 0.000133753 | 3.80941e-05 | 5(Loss) | true |
