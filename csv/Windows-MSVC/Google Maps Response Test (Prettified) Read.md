
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2333.14 | 0.0662799 | 1045.88ms | 25388 | 2560 | 121110 | 10377.4 | 0.239955 | 1.30014 | 1(Win) | true |
| Jsonifier (two-stage) | 2151.69 | 0.250041 | 1135.44ms | 25388 | 160 | 126660 | 11252.5 | 0.0555124 | 1.40993 | 2(Loss) | true |
| Glaze | 1482.47 | 0.0988613 | 1627.5ms | 25388 | 4890 | 1.27481e+06 | 16332.1 | 0.509251 | 2.0475 | 3(Loss) | true |
| simdjson (ondemand) | 1237.28 | 0.106923 | 1959.8ms | 25388 | 2560 | 1.12073e+06 | 19568.6 | 0.136751 | 2.45348 | 4(Loss) | true |
