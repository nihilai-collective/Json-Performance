
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2562.71 | 0.138757 | 110.108ms | 2889 | 40 | 89.0154 | 1075.1 | 0.0217081 | 0.940222 | 1(Win) | true |
| Glaze | 2154.27 | 0.119139 | 138.312ms | 2889 | 30 | 69.6506 | 1278.93 | 0.0234515 | 1.12463 | 2(Loss) | true |
| Jsonifier (two-stage) | 2068.16 | 0.0861594 | 141.423ms | 2889 | 160 | 210.791 | 1332.18 | 0.134467 | 1.17213 | 3(Loss) | true |
| simdjson (ondemand) | 1030.84 | 0.0586818 | 272.822ms | 2889 | 40 | 98.3974 | 2672.75 | 0.251913 | 2.37834 | 4(Loss) | true |
