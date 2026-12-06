
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3037.15 | 0.121562 | 119.202ms | 3808 | 40 | 84.5122 | 1195.72 | 0.0522969 | 0.797466 | 1(Win) | true |
| Jsonifier (two-stage) | 2415.47 | 0.183974 | 153.996ms | 3808 | 4890 | 37412.3 | 1503.47 | 0.113017 | 1.00696 | 2(Loss) | true |
| Glaze | 2323.36 | 0.0665252 | 161.819ms | 3808 | 40 | 43.2506 | 1563.08 | 0.158593 | 1.0477 | 3(Loss) | true |
| simdjson (ondemand) | 1351.94 | 0.032566 | 277.342ms | 3808 | 160 | 122.441 | 2686.21 | 0.590039 | 1.8137 | 4(Loss) | true |
