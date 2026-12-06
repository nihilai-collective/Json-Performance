
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3094.83 | 0.183184 | 249.197ms | 7932 | 2560 | 51322.1 | 2444.25 | 0.0457497 | 1(Win) | true |
| Jsonifier (two-stage) | 2681.3 | 0.0458026 | 289.566ms | 7932 | 320 | 534.324 | 2821.22 | 0.0961645 | 2(Loss) | true |
| Glaze | 1766.32 | 0.0372533 | 434.289ms | 7932 | 640 | 1629.06 | 4282.66 | 0.027611 | 3(Loss) | true |
| simdjson (ondemand) | 1033.5 | 0.0529068 | 739.695ms | 7932 | 160 | 2399.31 | 7319.34 | 0.0544493 | 4(Loss) | true |
