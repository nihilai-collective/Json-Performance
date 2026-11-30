
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3348.07 | 0.154802 | 241.165ms | 7932 | 40 | 489.317 | 2259.38 | 0.198407 | 1(Win) | true |
| Jsonifier (two-stage) | 2893.35 | 0.0533645 | 312.015ms | 7932 | 320 | 622.901 | 2614.46 | 0.0746408 | 2(Loss) | true |
| Glaze | 2008.57 | 0.0814678 | 398.791ms | 7932 | 160 | 1506.21 | 3766.14 | 0.275549 | 3(Loss) | true |
| simdjson (ondemand) | 1104.69 | 0.0568548 | 703.14ms | 7932 | 160 | 2425.15 | 6847.66 | 0.0267499 | 4(Loss) | true |
