
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1718.32 | 0.109759 | 189.432ms | 3370 | 4890 | 20608.5 | 1870.37 | 0.28634 | 1(Win) | true |
| Jsonifier (two-stage) | 1656.44 | 0.0466849 | 197.884ms | 3370 | 640 | 525.099 | 1940.23 | 0.0606035 | 2(Loss) | true |
| Glaze | 1395.66 | 0.192612 | 235.133ms | 3370 | 30 | 590.185 | 2302.77 | 0.425207 | 3(Loss) | true |
| simdjson (ondemand) | 1202.88 | 0.0934979 | 271.231ms | 3370 | 4890 | 30516.2 | 2671.83 | 0.0840766 | 4(Loss) | true |
