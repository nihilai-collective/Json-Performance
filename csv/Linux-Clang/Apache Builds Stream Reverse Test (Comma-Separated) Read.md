
----
### Apache Builds Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1433.51 | 0.149105 | 5079.48ms | 4211999 | 30 | 5.23698e+08 | 2.80212e+06 | 0.286301 | 3.52055 | 15.3435 | 2.96081 | 0.0156275 | 0.067871 | 0.00430047 | 1(Win) | true |
| simdjson (ondemand) | 1141.3 | 0.141712 | 6151.42ms | 4211999 | 30 | 7.46294e+08 | 3.51955e+06 | 0.0278825 | 4.39962 | 18.7394 | 3.33192 | 0.0118478 | 0.0676359 | 0.0043935 | 2(Loss) | true |
