
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2794.72 | 0.0383197 | 338.226ms | 9378 | 320 | 481.213 | 3200.16 | 0.0606048 | 1(Win) | true |
| Jsonifier (two-stage) | 2227.65 | 0.424233 | 428.858ms | 9378 | 1280 | 371317 | 4014.79 | 1.21296 | 2(Loss) | true |
| Glaze | 1833.39 | 0.173669 | 509.107ms | 9378 | 80 | 5741.78 | 4878.16 | 0.318519 | 3(Loss) | true |
| simdjson (ondemand) | 1786.3 | 0.144514 | 518.862ms | 9378 | 80 | 4188.16 | 5006.76 | 0.13525 | 4(Loss) | true |
