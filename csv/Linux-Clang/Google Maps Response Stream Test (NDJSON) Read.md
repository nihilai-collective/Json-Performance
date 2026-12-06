
----
### Google Maps Response Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1225.75 | 0.063159 | 5231.33ms | 4203059 | 80 | 3.41263e+08 | 3.27012e+06 | 0.164891 | 4.12556 | 18.0644 | 3.26967 | 0.0171616 | 0.0887954 | 0.00404728 | 1(Win) | true |
| simdjson (ondemand) | 998.655 | 0.130891 | 6331.29ms | 4203059 | 40 | 1.10403e+09 | 4.01375e+06 | 0.250166 | 5.07026 | 20.0048 | 3.46873 | 0.0245019 | 0.0887382 | 0.0035145 | 2(Loss) | true |
