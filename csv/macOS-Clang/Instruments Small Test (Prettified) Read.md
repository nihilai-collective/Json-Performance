
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3044.49 | 0.295434 | 315.476ms | 7932 | 30 | 1616.51 | 2484.67 | 0.618234 | 1(Win) | true |
| Jsonifier (two-stage) | 2672.83 | 0.0399651 | 287.693ms | 7932 | 640 | 818.774 | 2830.16 | 0.0534155 | 2(Loss) | true |
| Glaze | 1759.47 | 0.148495 | 434.026ms | 7932 | 1280 | 52171.8 | 4299.33 | 0.0302645 | 3(Loss) | true |
| simdjson (ondemand) | 983.302 | 0.0474377 | 759.58ms | 7932 | 160 | 2130.88 | 7693 | 0.0051998 | 4(Loss) | true |
