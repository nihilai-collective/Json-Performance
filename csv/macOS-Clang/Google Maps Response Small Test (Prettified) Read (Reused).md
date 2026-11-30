
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2549.28 | 0.0875194 | 437.993ms | 9378 | 30 | 282.823 | 3508.27 | 0.478295 | 1(Win) | true |
| Jsonifier | 2136.32 | 1.1162 | 389.301ms | 9378 | 160 | 349376 | 4186.44 | 0.0113474 | 2(Loss) | true |
| Glaze | 1837.79 | 0.095194 | 532.013ms | 9378 | 2560 | 54940 | 4866.48 | 0.974424 | 3(Loss) | true |
| simdjson (ondemand) | 1706.42 | 0.130013 | 634.209ms | 9378 | 160 | 7429.21 | 5241.13 | 0.378132 | 4(Loss) | true |
