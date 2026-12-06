
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3072.19 | 0.142237 | 136.71ms | 3808 | 160 | 452.319 | 1182.09 | 0.383203 | 1(Win) | true |
| Jsonifier (two-stage) | 2663.35 | 0.0591977 | 155.539ms | 3808 | 640 | 416.993 | 1363.55 | 0.0574431 | 2(Loss) | true |
| Glaze | 2341.58 | 0.1261 | 171.13ms | 3808 | 4890 | 18703.3 | 1550.91 | 0.0607237 | 3(Loss) | true |
| simdjson (ondemand) | 1165.74 | 0.0999633 | 325.773ms | 3808 | 2560 | 24826.3 | 3115.27 | 0.0606522 | 4(Loss) | true |
