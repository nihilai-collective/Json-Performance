
----
### Google Maps Response Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 868.951 | 0.0260537 | 7337.84ms | 4203059 | 80 | 1.1555e+08 | 4.61286e+06 | 0.212803 | 5.81137 | 26.7843 | 5.32241 | 0.0243159 | 0.089038 | 0.0042603 | 1(Win) | true |
| simdjson (ondemand) | 747.295 | 0.0700285 | 8419.17ms | 4203059 | 40 | 5.64359e+08 | 5.36381e+06 | 0.125947 | 6.75915 | 26.6345 | 5.1072 | 0.0349137 | 0.0879403 | 0.0069569 | 2(Loss) | true |
