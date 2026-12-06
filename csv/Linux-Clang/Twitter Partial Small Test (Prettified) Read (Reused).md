
----
### Twitter Partial Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8919.27 | 0.143194 | 43.3323ms | 3808 | 160 | 54.3885 | 407.163 | 0.298682 | 0.259431 | 1(Win) | true |
| Jsonifier | 8834.85 | 0.0918217 | 44.4534ms | 3808 | 320 | 45.5865 | 411.053 | 0.104045 | 0.261448 | 2(Loss) | true |
| simdjson (ondemand) | 7912.83 | 0.244474 | 49.0447ms | 3808 | 40 | 50.3564 | 458.95 | 0.0181541 | 0.294078 | 3(Loss) | true |
| Glaze | 3830.22 | 0.077 | 97.8501ms | 3808 | 320 | 170.56 | 948.141 | 0.0504531 | 0.627502 | 4(Loss) | true |
