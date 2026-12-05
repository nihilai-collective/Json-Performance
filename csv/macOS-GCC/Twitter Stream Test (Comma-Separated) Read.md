
----
### Twitter Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (generic) | 1611.96 | 0.169727 | 8799.05ms | 4219119 | 40 | 7.17952e+08 | 2.49613e+06 | 0.426749 | 1(Win) | true |
| simdjson (ondemand) | 1219.91 | 0.157912 | 5774.3ms | 4219119 | 40 | 1.08513e+09 | 3.29834e+06 | 4.26946 | 2(Loss) | true |
