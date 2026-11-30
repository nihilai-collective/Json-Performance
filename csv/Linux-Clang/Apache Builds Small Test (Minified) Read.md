
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1811.39 | 0.0744825 | 873.364ms | 2632 | 2560 | 2727.08 | 1385.72 | 0.0248287 | 2.92093 | 11.003 | 2.019 | 0.0018062 | 7.65815e-05 | 2.152e-05 | 1(Win) | true |
| simdjson (ondemand) | 1526.59 | 0.107524 | 886.935ms | 2632 | 1280 | 4000.83 | 1644.23 | 0.106879 | 3.45283 | 12.296 | 2.15046 | 0.00445479 | 4.51178e-05 | 7.71752e-06 | 2(Loss) | true |
