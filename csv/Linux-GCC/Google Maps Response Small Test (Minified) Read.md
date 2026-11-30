
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2500.43 | 0.0603538 | 883.871ms | 4390 | 4890 | 4993.63 | 1674.36 | 0.312276 | 2.09719 | 9.94693 | 1.70775 | 0.000599196 | 4.20644e-05 | 1.2624e-05 | 1(Win) | true |
| Glaze | 1884.41 | 0.0432962 | 935.363ms | 4390 | 320 | 296.091 | 2221.72 | 0.113357 | 2.78323 | 13.0267 | 2.59021 | 0.000568764 | 2.70501e-05 | 1.42369e-06 | 2(Loss) | true |
| Jsonifier (two-stage) | 1643.18 | 0.0874867 | 972.56ms | 4390 | 640 | 3179.96 | 2547.88 | 0.0147816 | 3.18266 | 14.6062 | 2.35786 | 0.00369483 | 9.46754e-05 | 4.55581e-05 | 3(Loss) | true |
| simdjson (reflection) | 1525.25 | 0.102549 | 992.347ms | 4390 | 640 | 5070.92 | 2744.88 | 0.137547 | 3.41071 | 13.2278 | 2.12187 | 0.00205688 | 9.68109e-05 | 4.73377e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1181.82 | 0.166731 | 1074.29ms | 4390 | 30 | 1046.6 | 3542.53 | 0.110909 | 4.41043 | 17.3155 | 3.06583 | 0.00302961 | 3.03721e-05 | 7.59301e-06 | 5(Loss) | true |
