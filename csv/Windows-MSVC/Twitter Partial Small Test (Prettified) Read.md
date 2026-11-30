
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 6134.12 | 0.192172 | 63.4671ms | 3808 | 640 | 828.418 | 592.031 | 0.610728 | 0.384384 | 1(Win) | true |
| Jsonifier | 6018.95 | 0.104879 | 65.5424ms | 3808 | 1280 | 512.553 | 603.359 | 0.399794 | 0.390282 | 2(Loss) | true |
| simdjson (ondemand) | 3758.44 | 0.200243 | 101.349ms | 3808 | 640 | 2395.93 | 966.25 | 0.322373 | 0.640238 | 3(Loss) | true |
| Glaze | 3003.64 | 0.132939 | 125.577ms | 3808 | 320 | 826.705 | 1209.06 | 0.285122 | 0.804253 | 4(Loss) | true |
