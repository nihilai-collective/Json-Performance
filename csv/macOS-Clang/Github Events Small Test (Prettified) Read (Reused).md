
----
### Github Events Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2292.67 | 0.183376 | 109.029ms | 2158 | 160 | 433.535 | 897.656 | 0.204975 | 1(Win) | true |
| Jsonifier (two-stage) | 2131.29 | 0.101239 | 115.433ms | 2158 | 320 | 305.821 | 965.628 | 0.106359 | 2(Loss) | true |
| Glaze | 1973.98 | 0.114378 | 121.053ms | 2158 | 640 | 910.078 | 1042.58 | 0.0626845 | 3(Loss) | true |
| simdjson (ondemand) | 1596.65 | 0.344985 | 147.831ms | 2158 | 30 | 593.206 | 1288.97 | 0.00775875 | 4(Loss) | true |
