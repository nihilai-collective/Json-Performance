
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2587.64 | 0.439977 | 5989.74ms | 631514 | 30 | 3.14586e+07 | 232744 | 0.0751619 | 1(Win) | true |
| Jsonifier (two-stage) | 2274.44 | 0.171268 | 6807.54ms | 631514 | 80 | 1.64536e+07 | 264795 | 0.286733 | 2(Loss) | true |
| Glaze | 1963.95 | 0.116824 | 7886.7ms | 631514 | 160 | 2.05349e+07 | 306656 | 0.0473188 | 3(Loss) | true |
| simdjson (ondemand) | 1115.51 | 0.178684 | 6906.25ms | 631514 | 320 | 2.97812e+08 | 539897 | 0.210282 | 4(Loss) | true |
