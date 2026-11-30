
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2730.75 | 0.0338051 | 1145.47ms | 11812 | 4890 | 9509.43 | 4125.16 | 0.0175579 | 1.86632 | 9.51482 | 1.61217 | 0.00146943 | 4.74891e-05 | 2.40475e-05 | 1(Win) | true |
| Glaze | 1906.86 | 0.0569323 | 1319.85ms | 11812 | 1280 | 14478.9 | 5907.51 | 0.0662383 | 2.64945 | 13.1073 | 2.62441 | 0.00142208 | 2.66546e-05 | 5.29123e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1727.38 | 0.093403 | 1392.53ms | 11812 | 160 | 5936.29 | 6521.34 | 0.00939313 | 2.93289 | 14.0935 | 2.25119 | 0.00735058 | 2.27523e-05 | 1.58737e-06 | 3(Loss) | true |
| simdjson (reflection) | 1574.56 | 0.0615567 | 1454.03ms | 11812 | 320 | 6206.25 | 7154.25 | 0.0354995 | 3.22889 | 12.8527 | 2.04974 | 0.00420018 | 3.96842e-05 | 2.06358e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1201.34 | 0.0475294 | 1675.12ms | 11812 | 640 | 12712.2 | 9376.89 | 0.00504924 | 4.22497 | 17.2155 | 3.078 | 0.00663176 | 2.07681e-05 | 6.34948e-06 | 5(Loss) | true |
