
----
### Twitter Partial Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7263.22 | 0.0920389 | 40.7856ms | 2889 | 320 | 39.0059 | 379.331 | 0 | 0.317666 | 1(Win) | true |
| Jsonifier (two-stage) | 7188.31 | 0.103386 | 40.9049ms | 2889 | 320 | 50.248 | 383.284 | 0.00733843 | 0.321102 | 2(Loss) | true |
| simdjson (ondemand) | 7032.8 | 0.0356874 | 41.7591ms | 2889 | 1280 | 25.0195 | 391.759 | 0.00757742 | 0.329031 | 3(Loss) | true |
| simdjson (reflection) | 6818.87 | 0.111394 | 43.1144ms | 2889 | 160 | 32.4126 | 404.05 | 0.114597 | 0.339689 | 4(Loss) | true |
| Glaze | 3190.04 | 0.0438806 | 93.2669ms | 2889 | 320 | 45.9619 | 863.678 | 1.21561 | 0.753217 | 5(Loss) | true |
