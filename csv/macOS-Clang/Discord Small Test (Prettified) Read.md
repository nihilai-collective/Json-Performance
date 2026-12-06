
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2228.02 | 0.0873279 | 290.532ms | 6701 | 80 | 501.923 | 2868.28 | 0.0540687 | 1(Win) | true |
| Jsonifier (two-stage) | 2070.22 | 0.0966531 | 315.426ms | 6701 | 80 | 712.142 | 3086.9 | 0.0477597 | 2(Loss) | true |
| Glaze | 1605.27 | 0.153203 | 404.179ms | 6701 | 160 | 5951.64 | 3980.99 | 0.00565218 | 3(Loss) | true |
| simdjson (ondemand) | 873.338 | 0.300467 | 739.281ms | 6701 | 320 | 154688 | 7317.41 | 0.142521 | 4(Loss) | true |
