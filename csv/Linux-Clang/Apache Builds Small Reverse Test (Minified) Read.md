
----
### Apache Builds Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1308.29 | 0.108188 | 918.602ms | 2632 | 160 | 689.351 | 1918.59 | 0.0547577 | 4.02103 | 16.0619 | 3.20859 | 0.00462339 | 5.69909e-05 | 2.37462e-06 | 1(Win) | true |
| simdjson (ondemand) | 720.147 | 0.045096 | 1070.12ms | 2632 | 2560 | 6324.78 | 3485.5 | 0.0328926 | 7.21914 | 30.924 | 5.91376 | 0.0101736 | 0.000111756 | 5.63972e-05 | 2(Loss) | true |
