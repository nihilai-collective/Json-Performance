
----
### Google Maps Response Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1398.17 | 0.115186 | 9491.84ms | 4203059 | 80 | 8.7236e+08 | 2.86685e+06 | 0.0136545 | 3.61041 | 16.6487 | 3.12761 | 0.0157514 | 0.0892965 | 0.000859026 | 1(Win) | true |
| simdjson (ondemand) | 1007.55 | 0.190937 | 6239.11ms | 4203059 | 80 | 4.61601e+09 | 3.9783e+06 | 0.17053 | 5.02048 | 18.8217 | 3.54481 | 0.0325273 | 0.0872618 | 0.0100062 | 2(Loss) | true |
