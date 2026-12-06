
----
### Apache Builds Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1409.52 | 0.0384771 | 9152.59ms | 124597 | 1280 | 1.34675e+06 | 84301.8 | 0.104213 | 3.59154 | 16.5065 | 3.2963 | 0.00785489 | 8.841e-06 | 4.39542e-06 | 1(Win) | true |
| simdjson (ondemand) | 930.655 | 0.0229255 | 6896.29ms | 124597 | 2560 | 2.1934e+06 | 127679 | 0.212442 | 5.42267 | 26.7076 | 5.30632 | 0.01153 | 1.51394e-05 | 9.6624e-06 | 2(Loss) | true |
