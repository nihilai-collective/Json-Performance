
----
### Stream Formats Small Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3589.58 | 0.0757981 | 6393.22ms | 16002591 | 80 | 8.30807e+08 | 4.25154e+06 | 0.0314742 | 1.40414 | 7.88139 | 1.31417 | 0.000801879 | 0.0362096 | 0.00617686 | 1(Win) | true |
| simdjson (ondemand) | 1965.42 | 0.125827 | 5442.93ms | 16002591 | 30 | 2.86378e+09 | 7.76488e+06 | 0.0490095 | 2.56128 | 12.7072 | 2.09888 | 0.00165062 | 0.0535691 | 0.00898959 | 2(Loss) | true |
