
----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1532.35 | 0.554091 | 7404.87ms | 1922245 | 80 | 3.51521e+09 | 1.19633e+06 | 0.417408 | 1(Win) | true |
| simdjson (reflection) | 1184.53 | 0.461688 | 10042.2ms | 1922245 | 160 | 8.16847e+09 | 1.54761e+06 | 0.354519 | 2(Loss) | true |
| Glaze | 777.051 | 0.555211 | 7030.79ms | 1833577 | 80 | 1.24884e+10 | 2.25035e+06 | 0.286987 | 3(Loss) | true |
