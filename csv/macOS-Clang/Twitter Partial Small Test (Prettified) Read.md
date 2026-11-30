
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 4532.04 | 0.122759 | 83.3973ms | 3808 | 320 | 309.646 | 801.316 | 0.0315787 | 1(Win) | true |
| Jsonifier (two-stage) | 3815.7 | 0.236277 | 95.2035ms | 3808 | 4890 | 24728.5 | 951.75 | 0.456119 | 2(Loss) | true |
| simdjson (ondemand) | 3679.82 | 0.326899 | 95.5558ms | 3808 | 2560 | 26644.6 | 986.895 | 0.623686 | 3(Loss) | true |
| Glaze | 2596.93 | 0.120063 | 143.019ms | 3808 | 160 | 451.037 | 1398.42 | 0.112055 | 4(Loss) | true |
