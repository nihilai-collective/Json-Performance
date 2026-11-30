
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2750.39 | 0.0784723 | 95.4807ms | 2632 | 320 | 164.122 | 912.625 | 0.0130136 | 0.872353 | 1(Win) | true |
| Jsonifier (two-stage) | 2228.11 | 0.157616 | 117.473ms | 2632 | 320 | 1008.9 | 1126.55 | 0.291248 | 1.0828 | 2(Loss) | true |
| Glaze | 1874.69 | 0.337964 | 135.585ms | 2632 | 1280 | 26210 | 1338.93 | 0.549794 | 1.29239 | 3(Loss) | true |
| simdjson (ondemand) | 1403.08 | 0.283409 | 184.302ms | 2632 | 4890 | 125702 | 1788.97 | 0.281161 | 1.73664 | 4(Loss) | true |
